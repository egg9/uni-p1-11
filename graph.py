from matplotlib.animation import FuncAnimation
import matplotlib.pyplot as plt
from matplotlib.figure import Figure
from matplotlib.colors import SymLogNorm
from matplotlib.axes import Axes
from itertools import takewhile
from itertools import islice
import random
import threading
import sys
import os
import queue as Queue
import time

#import faulthandler
#faulthandler.dump_traceback_later(30, repeat=True)

class Plot():

    def __init__(self, mosaic : tuple[Figure, dict[str, Axes]], memory : dict[str, list[float]], main_plot : bool):
        self.fig = mosaic[0]
        self.axd = mosaic[1]
        self.memory = memory

        self.axd["stat_graph"].set_title("Population of this sector")
        self.axd["stat_graph"].set_xlabel("Days")
        self.axd["stat_graph"].set_ylabel("Population")
        self.axd["stat_graph"].plot([], [], color = 'b', label = "susceptible")
        self.axd["stat_graph"].plot([], [], color = 'r', label = "infectious")
        self.axd["stat_graph"].plot([], [], color = 'g', label = "recovered")
        self.axd["stat_graph"].legend(
            loc='upper center', 
            bbox_to_anchor=(0.5, -0.30), 
            ncol=3,                       
            frameon=False,
            fontsize=8
        )

        if main_plot:
            self.axd["stat_graph"].set_title("Total across the town")
            
            ax = self.axd["heatmap"]
            ax.set_title("cells: infectious")
            ax.set_aspect("equal")
            ax.set_xlim(0, X_SIZE )
            ax.set_ylim(0, Y_SIZE )

            # Convert data spacing to points (1 inch = 72 points)
            diameter_pts = (1 / X_SIZE) * ax.get_window_extent().transformed(self.fig.dpi_scale_trans.inverted()).width * 72
            dot_size = (diameter_pts * 0.8) ** 2
            coords = [(x + 0.5, y + 0.5) for x in range(X_SIZE) for y in range(Y_SIZE)]
            x_coords, y_coords = zip(*coords)

            self.cell_dots = ax.scatter(x_coords, y_coords, c = [0.0 for _ in range(X_SIZE*Y_SIZE)], cmap = "Reds", norm = SymLogNorm(linthresh = 0.01, vmin = 0, vmax = 1), s = dot_size)
            self.fig.colorbar(self.cell_dots, ax = ax, label = "infectious/total")
    
        self.axd["rates"].set_title("rates")
        self.axd["rates"].set_xlabel("Days")
        for name, color in [("recovery_rate", "b"), ("transmission_rate", "r"), ("travel_rate", "g")]:
            self.axd["rates"].plot([], [], color = color, label = name)
        self.axd["rates"].legend(
            loc='upper center', 
            bbox_to_anchor=(0.5, -0.30), 
            ncol=3,                       
            frameon=False,
            fontsize=5
        )
    
        self.axd["r_t"].set_title("R\u209c")
        self.axd["r_t"].set_xlabel("Days")
        self.axd["r_t"].set_ylabel("Average infected")
        self.axd["r_t"].plot([], [], color = 'b', label = "R\u209c")

        self.axd["icu"].set_title("ICU")
        self.axd["icu"].set_xlabel("Days")
        self.axd["icu"].set_ylabel("Beds/Beds used")
        self.axd["icu"].plot([], [], color = 'g', label = "beds")
        self.axd["icu"].plot([], [], color = 'r', label = "cases")

if len(sys.argv) < 2:
    print("Did not recive a path to csv file")
    os._exit(0)
if not os.path.isfile(sys.argv[1]):
    print("Did not recive a valid path to csv file")
    os._exit(0)
csv_file_path = sys.argv[1]
def read_config(path = "grid_size.txt"):
    sizes = {}
    with open(path) as f:
        for line in f:
            parts = line.split()
            if len(parts) == 2 and parts[0] in ("x_size", "y_size"):
                sizes[parts[0]] = int(parts[1])
    return sizes["x_size"], sizes["y_size"]

X_SIZE, Y_SIZE = read_config()
#latest_infectious: dict[int, float] = {}  #cell number -> latest value

#long long cell -> (fig, axd, double values with respect for time callable by name, ?main_graph)
cell_to_graph: dict[str, Plot] = {
    "-1": Plot(
        plt.subplot_mosaic(
        [["stat_graph", "stat_graph", "heatmap"],
        ["rates", "r_t", "icu"]], layout="constrained"),
        dict(),
        True
        )
}

#queue for commands comming from the c program
queue = Queue.Queue()

def read_stdin():
    for str_pipe in sys.stdin:
        queue.put( str_pipe.strip() )

    queue.put("quit")

def read_csv():
    with open(csv_file_path, "r") as file:
        #set-up
        fields = file.readline().lower().strip().split(", ")
        for key in cell_to_graph.keys():
            cell_to_graph[key].memory = dict( [(fields[index], [0.0]) for index in range(2, len(fields))] )

        


        #reading
        while True:

            #buffer one day ahead
            day_buffer = [file.readline().lower().strip().split(", ")]
            if day_buffer == [['']]:
                break

            for cell in range( int(day_buffer[0][1]) ):
                day_buffer.append( file.readline().lower().strip().split(", ") )
            
            cell_to_graph["-1"].memory["heatmap"] = [0.0]*(int(day_buffer[0][1])+1)

            #assign variables
            sums = dict( zip(fields[2:], [0.0] * (len(fields)-2)))
            for cell in day_buffer:
                for field, value in zip(fields[2:], cell[2:]):
                    value = float(value)
                    
                    if (cell_to_graph.get(cell[fields.index("cell")]) != None):
                        cell_to_graph[cell[fields.index("cell")]].memory[field].append( value )

                    sums[field] += value

            #assign of averages
            for key in sums:
                if (key == "susceptible" or key == "recovered" or key == "infectious"):
                    cell_to_graph["-1"].memory[key].append( sums[key] )
                else:                
                    cell_to_graph["-1"].memory[key].append( sums[key] / len(day_buffer) )

            for cell in day_buffer:
                #latest_infectious[int(cell[1])] = float(cell[3])
                infectious = float(cell[fields.index("infectious")])

                if infectious == 0:
                    cell_to_graph["-1"].memory["heatmap"][int(cell[fields.index("cell")])] = 0

                else:
                    cell_to_graph["-1"].memory["heatmap"][int(cell[fields.index("cell")])] = infectious / (
                        float(cell[fields.index("susceptible")]) + 
                        infectious + 
                        float(cell[fields.index("recovered")]))

def flush_drawing(delay):
    for Plot in list(cell_to_graph.values()):
        try:
            if plt.fignum_exists(Plot.fig.number):
                Plot.fig.canvas.draw_idle()
                Plot.fig.canvas.flush_events()
        except:
            pass
    time.sleep(delay)



readin_thread = threading.Thread(target = read_stdin, daemon=True )
readin_thread.start()

manager = plt.get_current_fig_manager()
window = getattr(manager, "window", None)
if hasattr(window, "minsize"):          #type: ignore
    window.minsize(900, 400)            #type: ignore
elif hasattr(window, "setMinimumSize"): #type: ignore
    window.setMinimumSize(900, 400)     #type: ignore

#plt.tight_layout()
plt.ion()
plt.show(block=False)
#Main loop
while (True):

    figure = cell_to_graph["-1"].fig
    if not plt.fignum_exists(figure.number):
        plt.close('all')
        print("Main window closed -> exiting")
        os._exit(0)



    #Interpreting the commands
    command = []
    try:
        command = queue.get(timeout=0.05).lower().split(" ")
    except Queue.Empty:
        flush_drawing(0.1)
        continue

    match command[0]:
        case "open":
            if (len(command) == 2):
                if (cell_to_graph.get(command[1]) == None):
                    cell_to_graph[command[1]] = Plot(
                        plt.subplot_mosaic(
                        [["stat_graph", "stat_graph", "stat_graph"],
                        ["rates", "r_t", "icu"]], layout="constrained"),
                        dict(),
                        False
                        )
            continue

        case "close":
            if (len(command) == 2):
                if (cell_to_graph.get(command[1]) != None):

                    figure = cell_to_graph[command[1]].fig
                    if plt.fignum_exists(figure.number):
                        plt.close(figure)
                        flush_drawing(0.1)
                    cell_to_graph.pop(command[1], None)
            else:
                plt.close('all')
                cell_to_graph.clear()
                os._exit(0)

            continue

        case "update":
            pass

        case "quit":
            plt.close('all')
            os._exit(0)
            
        case _:
            flush_drawing(0.1)
            continue


    #Read file and update values
    read_csv()


    #Update the plots
    x_axis = list(range(len(cell_to_graph["-1"].memory["susceptible"][1:])))

    for key in list(cell_to_graph.keys()):
        if not plt.fignum_exists(cell_to_graph[key].fig.number):
            cell_to_graph.pop(key)
            continue
        
        plot = cell_to_graph[key]

        

        graphs = dict( [(x.get_label(), x ) for x in plot.axd["stat_graph"].get_lines()] )
        graphs["susceptible"].set_data(x_axis, plot.memory["susceptible"][1:])
        graphs["infectious"].set_data(x_axis, plot.memory["infectious"][1:])
        graphs["recovered"].set_data(x_axis, plot.memory["recovered"][1:])
        plot.axd["stat_graph"].relim()
        plot.axd["stat_graph"].autoscale_view()
        
        if key == "-1":
            
            #plot.axd["heatmap"].plot(x_axes, plot.memory["susceptible"], color = 'b', label = "susceptible")
            plot.cell_dots.set_array(plot.memory["heatmap"])
    
        for line in plot.axd["rates"].get_lines():
            line.set_data(x_axis, plot.memory[ str(line.get_label()) ][1:])
        plot.axd["rates"].relim()
        plot.axd["rates"].autoscale_view()
    
        plot.axd["r_t"].get_lines()[0].set_data(x_axis, plot.memory["r_t"][1:])
        plot.axd["r_t"].relim()
        plot.axd["r_t"].autoscale_view()

        graphs = dict( [(x.get_label(), x ) for x in plot.axd["icu"].get_lines()] )
        graphs["beds"].set_data(x_axis, plot.memory["icu_beds"][1:])
        graphs["cases"].set_data(x_axis, [ plot.memory["infectious"][1:][index] * plot.memory["icu_cases"][1:][index] for index in x_axis])
        plot.axd["icu"].relim()
        plot.axd["icu"].autoscale_view()

        #Show plots
        flush_drawing(0.1)

    """if latest_infectious:
        cells = sorted(latest_infectious)
        main_plot = cell_to_graph["-1"]
        main_plot.cell_dots.set_offsets([(j % X_SIZE, j // X_SIZE) for j in cells])
        values = [latest_infectious[j] for j in cells]
        main_plot.cell_dots.set_array(values)
        main_plot.cell_dots.set_clim(0, max(values) or 1)
        """

    plt.show(block=False)


plt.close('all')
os._exit(0)
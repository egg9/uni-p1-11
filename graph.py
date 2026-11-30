from matplotlib.animation import FuncAnimation
import matplotlib.pyplot as plt
from matplotlib.figure import Figure
from matplotlib.axes import Axes
from itertools import islice
import random
import threading
import sys
import queue as Queue

class Plot():

    def __init__(self, mosaic : tuple[Figure, dict[str, Axes]], memory : dict[str, list[float]], main_plot : bool):
        self.fig = mosaic[0]
        self.axd = mosaic[1]
        self.memory = memory

        
        self.axd["stat_graph"].plot([], [], color = 'r', label = "susceptible")
        self.axd["stat_graph"].plot([], [], color = 'g', label = "infectious")
        self.axd["stat_graph"].plot([], [], color = 'b', label = "recovered")

        if main_plot:
            pass
            #self.axd["heatmap"].plot([], [], color = 'b', label = "susceptible")
    
        self.axd["rates"].set_title("rates")
        self.axd["rates"].plot([], [], color = 'b', label = "susceptible")
    
        self.axd["r_t"].set_title("Effective reproduction number R\u2081")
        self.axd["r_t"].plot([], [], color = 'b', label = "susceptible")

        #self.axd["icu"].plot([], [], color = 'b', label = "susceptible")


#How to communicate with the csv file
csv_present = dict()
"""    
    "day": 0,
    "cell": 1,
    "susceptible": 2,
    "infectious": 3,
    "recovered": 4,
    #
    "recovery_rate": 5,
    "transmission_rate": 6,
    "immunity_wane": 7,
    #
    "duration": 8,
    "R_t": 9
"""

#long long cell -> (fig, axd, double/int values with respect for time)
cell_to_graph: dict[str, Plot] = {
    "-1": Plot(
        plt.subplot_mosaic(
        [["stat_graph", "stat_graph", "heatmap"],
        ["rates", "r_t", "icu"]], layout="constrained"),
        dict(),
        True
        )
}

if len(sys.argv) < 2:
    exit(0)
csv_file_path = sys.argv[1]


def read_csv():
    day = 0 
    with open(csv_file_path, "r") as file:
        fields = file.readline().lower().strip().split(", ")
        for key in cell_to_graph.keys():
            cell_to_graph[key].memory = dict( [(fields[index], [0.0]) for index in range(2, len(fields))] )

        sums = [0.0] * (len(fields)-2)
        for line_number, line in enumerate(islice(file, 1, None), start=2):
            splitted_line_inner = line.split(", ")
            
            for index, part in enumerate( splitted_line_inner[2:] ):
                if (day != int(splitted_line_inner[0])):
                    day = int(splitted_line_inner[0])
                    cell_to_graph["-1"].memory[fields[index+2]][-1] = sums[index]/((line_number-2)/(day+1))
                    cell_to_graph["-1"].memory[fields[index+2]].append(0)

                number = float(part)
                sums[index] += number
                if (cell_to_graph.get(splitted_line_inner[1]) != None):
                    cell_to_graph[splitted_line_inner[1]].memory[fields[index+2]].append(number)



#queue for commands comming from the c program
queue = Queue.Queue()

def read_stdin():
    for str_pipe in sys.stdin:
        queue.put( str_pipe.strip() )

    plt.close('all')
    queue.put("quit")

threading.Thread(target = read_stdin, daemon=True ).start()

plt.ion()
#Main loop
while (True):

    #Interpreting the commands
    command = []
    try:
        command = queue.get(timeout=0.05).lower().split(" ")
    except Queue.Empty:
        plt.pause(0.05)            # keeps the GUI alive
        continue

    match command[0]:
        case "open":
            if (len(command) == 2):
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
                if (command[1] == "-1"):
                    exit(0)
                figure = cell_to_graph[command[1]].fig
                if plt.fignum_exists(figure.number):
                    plt.close(figure)
                    plt.pause(0.1)
                cell_to_graph.pop(command[1])
            else:
                break

            continue

        case "update":
            pass

        case "quit":
            exit(0)
            
        case _:
            plt.pause(0.1)
            continue


    #Read file and update values
    read_csv()


    #Update the plots
    x_axis = list(range(len(cell_to_graph["-1"].memory["susceptible"])))

    for key in cell_to_graph.keys():
        if not plt.fignum_exists(cell_to_graph[key].fig.number):
            continue
        
        plot = cell_to_graph[key]

        graphs = dict( [(x.get_label(), x ) for x in plot.axd["stat_graph"].get_lines()] )
        graphs["susceptible"].set_data(x_axis, plot.memory["susceptible"])
        graphs["infectious"].set_data(x_axis, plot.memory["infectious"])
        graphs["recovered"].set_data(x_axis, plot.memory["recovered"])
        plot.axd["stat_graph"].relim()
        plot.axd["stat_graph"].autoscale_view()
        
        if key == "-1":
            pass
            #plot.axd["heatmap"].plot(x_axes, plot.memory["susceptible"], color = 'b', label = "susceptible")
    
        plot.axd["rates"].get_lines()[0].set_data(x_axis, plot.memory["recovery_rate"])
        plot.axd["rates"].relim()
        plot.axd["rates"].autoscale_view()
    
        plot.axd["r_t"].get_lines()[0].set_data(x_axis, plot.memory["r_t"])
        plot.axd["r_t"].relim()
        plot.axd["r_t"].autoscale_view()

        #plot.axd["icu"].get_lines()[0].set_data(x_axis, plot.memory["icu"])


    #Show plots
    plt.show(block=False)
    plt.pause(0.2)


plt.close('all')
sys.exit(0)
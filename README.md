<h1>!!!Make sure Python and matplotlib are installed on the user's computer before running; otherwise, the C program will try to open and run Python.!!!</h1>


<h1>User manual</h1>
This user manual explains how to use the program. The manual is split into 3 sections: basic usage, advanced usage, and errors. Every section will add more technical knowledge about the program, but will also assume that the user is more technologically advanced.

<h2>Basic usage</h2>
The program will first ask whether the user wants to load start values from the config file located in the project directory. Depending on the answer, the program will load them or ask the user to enter them manually. 
After entering values within range, the basic reproduction number will appear on the screen. When all setup tasks are finished, the program will create a CSV file to store the results of the entire simulation; the file path will also be provided as text in the console. 

<h3>1. Skip ahead a number of days</h3>
The user will be asked to provide a number of days the simulation must process; The number must be a positive integer. This action calculates development, saves the results to a CSV file, and calls Python in order to refresh the graphs:
The top left graph displays the total number of susceptible, infectious and recovered for all towns. The top right displays the amount of infectious for each individual town. The bottom left graph displays three different rates: Travel rate, recovery rate and transmission rate. The bottom middle graph displays the effective reproduction number and the bottom right displays 1.3 percent of the total amount of infectious as well as the total amount of ICU beds available in the country.

<h3>2. Add a restriction</h3>
The user will be asked a yes-or-no question for each restriction available and will apply or remove the restriction as long as the user does not try to repeatedly apply or remove in a row. Adding a restriction multiplies the transmission rate by a fixed percentage (See \ref{mitigationpolicies}). Stopping flights as a restrictions stops new infections from appearing in a random cell in the grid.

<h3>3. Select a cell in the grid</h3>
For more precision, the simulation runs as a grid of SIRS simulations. This option lets the user inspect a selected cell by inputting its x and y coordinates as shown in \vref{fig:Grid_selection}
When an x and y coordinate is selected, the following window will open with the same graphs as before but without the heatmap and only the size of the compartmental groups for the chosen cell:
Now there are two windows open which you can freely shift between them.

<h3>4. Exit</h3>
The program will terminate shortly after the user selects this option.

<h2>Advanced usage</h2>
This is the second part of the user manual. This part will cover more advanced usage of the program. 

<h3>Simulations directory</h3>
In the project directory, another directory called simulations holds all saved CSV files named after the date on which they were created. The file is written in a human-readable way and can be imported into programs like Excel as it is.

<h3>Config file</h3>
The first question the program asks is whether the user wants to use the config file's values. The config file in the project directory can be used to load values instead of entering each value by hand. This feature can be useful if the user needs to run the simulation multiple times with the same starting values or if a simulation with the same starting values needs to run on another computer.  

<h3>graph.py</h3>
This is the Python program used to graphically display results of the simulation. This program can be used on its own as long as a CSV file created by the C program is included as an argument.
```sh
Project_directory>python graph.py yyyy-mm-dd_HH-MM-SS.csv
```

For the user's convenience, Python's text output is written to a file called python\_std.txt instead of the console used by the C program. If Python crashes, the user can see what happened in that file.

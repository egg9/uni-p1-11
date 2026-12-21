\section{User manual}
This user manual explains how to use the program. The manual is split into 3 sections: basic usage, advanced usage, and errors. Every section will add more technical knowledge about the program, but will also assume that the user is more technologically advanced.

\subsection{Basic usage}
The program will first ask whether the user wants to load start values from \vref{fig:first_menu} located in the project directory. Depending on the answer, the program will load them or ask the user to enter them manually. 
 \begin{figure} [H]
     \centering
     \includegraphics[width=0.5\linewidth]{sections/User documentation/Input values.png}
     \caption{How a user can input starting values manually. Definitions can be found in \hyperref[tab:model_parameters]{Table 9.2}.}
     \label{fig:start_input}
 \end{figure}
 \noindent
 After entering values within range, the basic reproduction number will appear on the screen. When all setup tasks are finished, the program will create a CSV file to store the results of the entire simulation; the file path will also be provided as text in the console. 

  \begin{figure} [H]
     \centering
     \includegraphics[width=0.5\linewidth]{sections/User documentation/Menu.png}
     \caption{The list of available instructions.}
     \label{fig:first_menu}
 \end{figure}

\subsubsection{1. Skip ahead a number of days}
The user will be asked to provide a number of days the simulation must process; The number must be a positive integer. This action calculates development, saves the results to a CSV file, and calls Python in order to refresh the graphs:
\begin{figure}[H]
    \centering
    \includegraphics[width=0.6\linewidth]{Skærmbillede 2026-12-11 kl. 13.25.05.png}
    \caption{The graph window shown while the program runs}
    \label{fig:placeholder}
\end{figure}
\noindent
The top left graph displays the total number of susceptible, infectious and recovered for all towns. The top right displays the amount of infectious for each individual town. The bottom left graph displays three different rates: Travel rate, recovery rate and transmission rate. The bottom middle graph displays the effective reproduction number and the bottom right displays 1.3 percent of the total amount of infectious as well as the total amount of ICU beds available in the country.

\subsubsection{2. Add a restriction}
The user will be asked a yes-or-no question for each restriction available and will apply or remove the restriction as long as the user does not try to repeatedly apply or remove in a row. Adding a restriction multiplies the transmission rate by a fixed percentage (See \ref{mitigationpolicies}). Stopping flights as a restrictions stops new infections from appearing in a random cell in the grid.

\subsubsection{3. Select a cell in the grid}
For more precision, the simulation runs as a grid of SIRS simulations. This option lets the user inspect a selected cell by inputting its x and y coordinates as shown in \vref{fig:Grid_selection}
\begin{figure}[H]
    \centering
    \includegraphics[width=0.6\linewidth]{sections/User documentation/Grid selection.png}
    \caption{User input for selecting a cell}
    \label{fig:Grid_selection}
\end{figure}
\noindent
When an x and y coordinate is selected, the following window will open with the same graphs as before but without the heatmap and only the size of the compartmental groups for the chosen cell:
\begin{figure}[H]
    \centering
    \includegraphics[width=0.6\linewidth]{sections/User documentation/Cell.png}
    \caption{The graph window shown when choosing a cell}
    \label{fig:placeholder}
\end{figure}
\noindent
Now there are two windows open which you can freely shift between them.

\subsubsection{4. Exit}
The program will terminate shortly after the user selects this option.

\subsection{Advanced usage}
This is the second part of the user manual. This part will cover more advanced usage of the program. 

\subsubsection{Simulations directory}
In the project directory, another directory called simulations holds all saved CSV files named after the date on which they were created. The file is written in a human-readable way and can be imported into programs like Excel as it is.

\subsubsection{Config file}
The first question the program asks is whether the user wants to use the config file's values. The config file in the project directory can be used to load values instead of entering each value by hand. This feature can be useful if the user needs to run the simulation multiple times with the same starting values or if a simulation with the same starting values needs to run on another computer.  

\label{config_file}
  \begin{figure} [H]
     \centering
     \includegraphics[width=0.5\linewidth]{sections/User documentation/Config.png}
     \caption{The config file is used for fast data insertion.}
     \label{fig:first_menu}
 \end{figure}

\subsubsection{graph.py}
This is the Python program used to graphically display results of the simulation. This program can be used on its own as long as a CSV file created by the C program is included as an argument.
\newline\lstinline{Project_directory:>python graph.py yyyy-mm-dd_HH-MM-SS.csv}

For the user's convenience, Python's text output is written to a file called python\_std.txt instead of the console used by the C program. If Python crashes, the user can see what happened in that file.

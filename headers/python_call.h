#ifndef PYTHON_CALL_H
#define PYTHON_CALL_H

#include <stdio.h>
#include <stdlib.h>

#include "variables.h"

//open the graphing script and makes the main graph
//@returns 
//false if the connection could not be opened or if a connection was made
//true if the connection was opened successfully
bool open_graph_connection(char *csv_file_path);
//updates every open graph
bool update_graphs(void);
//closes the connection to the graphing script and every graph
bool close_graph_connection(bool crashed);

//both functions return true for sending the information to the graphing script
//opens a specialised graph for that cell
bool open_graph_cell(long long cell);
//closes a specialised graph for that cell
bool close_graph_cell(long long cell);

#endif
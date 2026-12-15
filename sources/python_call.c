#include "../headers/python_call.h"

#ifdef _WIN32
#define PLOT_CMD "python -u graph.py"
#define python_command_size 80
#define popen _popen
#define pclose _pclose
#else
#define PLOT_CMD "python3 -u graph.py"
#define python_command_size 80
#endif

// The pointer to the script and its stdin
static FILE *graph = NULL;
static char csv_file_path_static[python_command_size] = "\0";

static void reopen(void)
{
    close_graph_connection(true);
    open_graph_connection(csv_file_path_static);
    update_graphs();
}
/**@returns
 * false if the message was not sendt
 * true if the message was sendt
 * */
static bool flush_command(bool reopen_b)
{
    if (fflush(graph) != 0)
    {
        fprintf(stderr, "Lost connection to the graphing script\n");

        if (reopen_b)
        {
            fprintf(stderr, "Restoring the connetion\n");
            reopen();
        }

        return false;
    }
    return true;
}

bool open_graph_connection(char *csv_file_path)
{
    if (graph != NULL)
    {
        fprintf(stderr, "Connection to the graphing script has been already established\n");
        return false;
    }
    if (csv_file_path == NULL)
    {
        csv_file_path = csv_file_path_static;
    }
    else
    {
        strncpy(csv_file_path_static, csv_file_path, sizeof(csv_file_path_static));
    }

    char python_command[python_command_size];
    FILE *fptr = fopen("python_std.txt", "w");
    if (!fptr)
    {
        fprintf(stderr, "Could not open or create an output file for python\n");
        snprintf(python_command, python_command_size, "%s %s", PLOT_CMD, csv_file_path);
    }
    else
    {
        snprintf(python_command, python_command_size, "%s %s > python_std.txt 2>&1", PLOT_CMD, csv_file_path);
    }
    fclose(fptr);

    graph = popen(python_command, "w");
    if (!graph)
    {
        fprintf(stderr, "Can not open graph\n");
        return false;
    }

    return true;
}

bool update_graphs(void)
{
    if (graph == NULL)
    {
        return false;
    }

    if (fprintf(graph, "update\n") >= 0)
    {
        if (!flush_command(true))
        {
            return false;
        }
    }
    else
    {
        return false;
    }

    return true;
}

bool close_graph_connection(bool crashed)
{
    if (graph == NULL)
    {
        fprintf(stderr, "No connection to the graphing script, has been established\n");
        return false;
    }

    if (!crashed && fprintf(graph, "close\n") >= 0)
    {
        flush_command(false);
    }

    pclose(graph);
    graph = NULL;
    return true;
}

bool open_graph_cell(long long cell)
{
    if (graph == NULL)
    {
        fprintf(stderr, "No connection to the graphing script, has been established\n");
        return false;
    }
    if (cell < -1)
    {
        fprintf(stderr, "open_graph_cell did not receive correct input, expected 'cell' >= -1 got %lld\n", cell);
        return false;
    }

    if (fprintf(graph, "open %lld\n", cell) >= 0)
    {
        if (!flush_command(true))
        {
            return false;
        }
    }
    else
    {
        return false;
    }

    return true;
}

#include "../headers/python_call.h"

#ifdef _WIN32
#define PLOT_CMD "python graph.py"
#define python_command_size 69
#define popen _popen
#define pclose _pclose
#else
#define PLOT_CMD "python3 graph.py"
#define python_command_size 70
#endif

// The pointer to the script and its stdin
static FILE *graph = NULL;
// stores what cells has been opened
// the first index is the lenght of the list
static long long *graphs = NULL;
static char python_command[python_command_size] = "\0";

static int array_locate(const long long *haystack, const long long needle, size_t size)
{
    for (int i = 1; i < size; ++i)
    {
        if (haystack[i] == needle)
        {
            return i;
        }
    }

    return -1;
}

/**@returns
 * false if the message was not sendt
 * true if the message was sendt
 * */
static bool flush_command(void)
{
    if (fflush(graph) != 0)
    {
        fprintf(stderr, "Lost connection to the graphing script, restoring the connetion\n");

        close_graph_connection();
        open_graph_connection(python_command);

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

    FILE *fptr = fopen("python_std.txt", "w");
    if (!fptr)
    {
        fprintf(stderr, "Could not open or create an output file for python\n");
        snprintf(python_command, python_command_size, "%s %s", PLOT_CMD, csv_file_path);
    }
    else
    {
        snprintf(python_command, python_command_size, "%s %s 2>python_std.txt", PLOT_CMD, csv_file_path);
        fclose(fptr);
    }

    graph = popen(python_command, "w");
    if (!graph)
    {
        fprintf(stderr, "Can not open graph\n");
        return false;
    }

    graphs = (long long *)malloc(sizeof(long long));
    graphs[0] = 0;
    return true;
}

bool update_graphs(void)
{
    if (graph == NULL)
    {
        return false;
    }

    fprintf(graph, "update\n");
    if (!flush_command())
    {
        return false;
    }

    return true;
}

bool close_graph_connection(void)
{
    if (graph == NULL)
    {
        fprintf(stderr, "No connection to the graphing script, has already been established\n");
        return false;
    }

    fprintf(graph, "close\n");
    flush_command();

    free(graphs);

    pclose(graph);
    return true;
}

bool open_graph_cell(long long cell)
{
    if (graph == NULL)
    {
        fprintf(stderr, "No connection to the graphing script, has already been established\n");
        return false;
    }
    if (cell < -1)
    {
        fprintf(stderr, "open_graph_cell did not receive correct input, expected 'cell' >= -1 got %lld\n", cell);
        return false;
    }

    if (array_locate(graphs, cell, graphs[0]) != -1)
    {
        fprintf(stderr, "Cell %lld is already opened\n", cell);
        return false;
    }


    long long *temp_ptr = (long long *)realloc(graphs, (graphs[0] + 1) * sizeof(long long));
    if (temp_ptr == NULL)
    {
        fprintf(stderr, "Can not reserve memory in open_graph_cell\n");
        return false;
    }
    else
    {
        graphs = temp_ptr;
    }

    fprintf(graph, "open %lld\n", cell);
    if (!flush_command())
    {
        return false;
    }

    graphs[graphs[0]] = cell;
    ++graphs[0];

    return true;
}

bool close_graph_cell(long long cell)
{
    if (graph == NULL)
    {
        fprintf(stderr, "Non connection to the graphing script has been already established\n");
        return false;
    }
    if (cell < 0)
    {
        fprintf(stderr, "close_graph_cell did not receive correct input, expected 'cell' >= 0 got %lld\n", cell);
        return false;
    }

    fprintf(graph, "close %lld\n", cell);
    if (!flush_command())
    {
        return false;
    }

    int located_index = array_locate(graphs, cell, graphs[0]);
    if (located_index == -1)
    {
        fprintf(stderr, "choosen cell is not open: %lld\n", cell);
        return false;
    }
    else if (located_index != graphs[0])
    {
        memmove(graphs + located_index, graphs + located_index + 1, (graphs[0] - located_index) * sizeof(long long));
    }

    --graphs[0];
    return true;
}

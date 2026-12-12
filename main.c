#include <stdio.h>
#include <stdbool.h>

#include "variables.h"

#include "calculations.h"
#include "input.h"
#include "snapshot.h"
#include "python_call.h"
#include "restrictions.h"
#include "menu.h"

#define MAX_TRY 3

int main(void)
{
#ifndef _WIN32
    signal(SIGPIPE, SIG_IGN); // set once, applies for the rest of the run
#endif
    // Initial stats are inputted, and the result is fed into stats_t stats to be saved
    grid_t *town;
    {
        int x_size = 0, y_size = 0;
        stats_t town_stats = {0};
        stats_const_t town_stats_const = {0};

        bool from_config = load_config("config.txt", &x_size, &y_size, &town_stats, &town_stats_const);
        if (from_config)
        {
            printf("Loaded the start values from config.txt\n");
            town = create_grid(x_size, y_size);
            if (town == NULL)
            {
                printf("config.txt has an illegal grid size, type the values in instead\n");
                from_config = false;
            }
        }

        if (!from_config)
        {
            town_stats = (stats_t){0};
            town_stats_const = (stats_const_t){0};

            while (true)
            {
                int x = input_grid_size_x(); //Don't need to check for error, because 0 is illigal
                int y = input_grid_size_y(); //Don't need to check for error, because 0 is illigal
                town = create_grid(x, y);

                if (!town)
                {
                    break;
                }

                printf("illegal input, try again\n");
            }

            while (InputFirstDay(&town_stats, &town_stats_const) == false)
            {
                printf("illegal input, try again\n");
            }
        }

        initialize_grid(town, town_stats, town_stats_const);
    }

    snapshot_t *town_snapshots;
    for (int i = 1; (town_snapshots = initialize_snapshots()) == NULL; ++i)
    {
        fprintf(stderr, "can not initialize snapshots\n");
        if (i > MAX_TRY)
        {
            exit(EXIT_FAILURE);
        }
    }
    create_snapshot(town_snapshots, town);

    // getting a path to a new csv file and making sure the function run successfully
    char csv_file_path[CSV_FILE_PATH_PART_FULLSIZE] = "\0";
    for (int i = 1; generate_csv(csv_file_path) == false; ++i)
    {
        fprintf(stderr, "can not get a path to a CSV file\n");
        if (i > MAX_TRY)
        {
            exit(EXIT_FAILURE);
        }
    }

    // opens connection to python and making sure the function run successfully
    for (int i = 1; open_graph_connection(csv_file_path) == false; ++i)
    {
        fprintf(stderr, "can not open connection to python\n");
        if (i > MAX_TRY)
        {
            exit(EXIT_FAILURE);
        }
    }

    bool running = true;
    while (running)
    {
        print_menu();
        int choice = check_int("Choose an option: ");
        if (choice == -1)
        {
            choice = MENU_EXIT;
        }

        switch (choice)
        {
        case MENU_SKIP_DAYS:
            skip_days(town_snapshots, town);
            break;

        case MENU_ADD_RESTRICTION:
            set_restrictions(town, 'Y');
            break;

        case MENU_SELECT_CELL:
            printf("Select a cell in the grid to highlight [x y]: \n");

            char inp[32];
            bool error = false;

            int x, y = 0;
            char * terminator = NULL;
            do
            {
                if (fgets(inp, sizeof(inp), stdin) == NULL)
                {
                    fprintf(stderr, "An error occurred, operation cannot be performed\n");
                    break;
                }
                else if ((terminator = strchr(inp, '\n')) == NULL)
                {
                    fprintf(stderr, "Input too large, try again\n");
                    continue;
                }
                clear_input_line();

                terminator = strchr(inp, ' ');
                *terminator = '\0';

                x = str2int(inp, &error);
                if (error)
                {
                    fprintf(stderr, "Illegal input, try again\n");
                    continue;
                }
                y = str2int(terminator+1, &error);
                if (error)
                {
                    fprintf(stderr, "Illegal input, try again\n");
                    continue;
                }
            } while (error);

            if (x < town->x_size && y < town->y_size)
            {
                open_graph_cell((long long)y * town->x_size + x);
                break;
            }
            fprintf(stderr, "Cell does not exist\n");

            break;

        case MENU_EXIT:
            running = false;
            close_graph_connection(false);
            break;

        default:
            printf("Unknown option, choose a number from %d to %d\n", MENU_SKIP_DAYS, MENU_EXIT);
            break;
        }
        if (running)
        {
            create_record_csv(town_snapshots, csv_file_path);
            update_graphs();
            empty_snapshots(town_snapshots);
        }
    }

    free_snapshots(town_snapshots);
    free_grid(town);
    return 0;
}
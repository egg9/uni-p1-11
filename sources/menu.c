#include "menu.h"
#include <stdlib.h>
#include <time.h>
#include "restrictions.h"


void print_menu(void)
{
    printf("\n----- Menu -----\n");
    printf("%d. Skip ahead a number of days\n", MENU_SKIP_DAYS);
    printf("%d. Add a restriction\n", MENU_ADD_RESTRICTION);
    printf("%d. Select a cell in the grid\n", MENU_SELECT_CELL);
    printf("%d. Save CSV file\n", MENU_SAVE_CSV);
    printf("%d. Exit\n", MENU_EXIT);
}

void skip_days(snapshot_t *snapshot, grid_t *town)
{
    srand((unsigned)time(NULL));
    int days = check_int("How many days ahead do you want to skip? ");
    if (days < 1)
    {
        printf("The number of days must be at least 1\n");
        return;
    }
    int check; //If you said this yes to disable flights then the code further dow is not run
    if (state[3] == active){
        check = 0;
    } else {
        check = 1;
    }
    for (int day = 0; day < days; day++) {
        double total_susceptible = 0;
        double total_infectious = 0;
        double total_recovered = 0;
        double total_R_t = 0;
        long long cells = (long long)town->x_size * town->y_size;

        stats_t *yesterday = calloc(1, cells * sizeof(stats_t));
        if (yesterday == NULL)
        {
            fprintf(stderr, "Can't reserve memory for yesterday's copy\n");
            return;
        }
        memcpy(yesterday, town->stats, cells * sizeof(stats_t));

        double neighbour_infectious;
        double new_infectious = 0;
        for (int y = 0; y < town->y_size; y++)
        {
            for (int x = 0; x < town->x_size; x++)
            {
                neighbour_infectious = 0;
                long long index = (long long)y * town->x_size + x;

                int adjacent_cells = 0;

                if (x > 0)
                {
                    neighbour_infectious += yesterday[index - 1].infectious;
                    adjacent_cells += 1;
                }
                if (x < town->x_size - 1)
                {
                    neighbour_infectious += yesterday[index + 1].infectious;
                    adjacent_cells += 1;
                }
                if (y > 0)
                {
                    neighbour_infectious += yesterday[index - town->x_size].infectious;
                    adjacent_cells += 1;
                }
                if (y < town->y_size - 1)
                {
                    neighbour_infectious += yesterday[index + town->x_size].infectious;
                    adjacent_cells += 1;
                }

                double town_population = town->stats[index].susceptible + town->stats[index].infectious + town->stats[index].recovered;
                town_population = (town_population == 0) ? 1: town_population;
                new_infectious = 0;

                if (adjacent_cells > 0)
                {
                    new_infectious = (town->stats_const.transmission_rate * town->stats[index].susceptible *
                                      neighbour_infectious * (town->stats_const.travel_rate / adjacent_cells)) /
                                     town_population;
                }

                town->stats[index].infectious += new_infectious;
                town->stats[index].susceptible -= new_infectious;
                CalcNextDay(&town->stats[index], town->stats_const);
            }
        }
        if (check == 1) {
            int from = rand() % cells;
            int to;
            do {
                to = rand() % cells;
            } while (to == from && cells > 1); //don't go to the same cell

            //How many infected travels today
            double travellers = town->stats[from].infectious * town->stats_const.travel_rate;

            double to_population = town->stats[to].susceptible + town->stats[to].infectious + town->stats[to].susceptible;
            if (to_population > 0 && travellers > 0) {
                double travel_infected = town->stats_const.transmission_rate * town->stats[to].susceptible * travellers /to_population;

                if (travel_infected > town->stats[to].susceptible) {
                    travel_infected = town->stats[to].susceptible;
                }

                town->stats[to].infectious += travel_infected;
                town->stats[to].susceptible -= travel_infected;
            }
        }
        free(yesterday);

        for (long long index = 0; index < cells; ++index)
        {
            total_susceptible += town->stats[index].susceptible;
            total_infectious += town->stats[index].infectious;
            total_recovered += town->stats[index].recovered;
            total_R_t += town->stats[index].R_t;
        }

        create_snapshot(snapshot, town);
        /* printf("Transmission rate: %lf\n", town->stats_const.transmission_rate);

        // one point per day for the whole town
        stats_t town_total = {
            .susceptible = total_susceptible,
            .infectious = total_infectious,
            .recovered = total_recovered,
            .R_t = total_R_t / cells // average R_t, not the sum
        };

        printf("susceptible: %d\n", (int)total_susceptible);
        printf("infectious: %d\n", (int)total_infectious);
        printf("recovered: %d\n", (int)total_recovered);
        printf("total population: %d\n", (int)(total_susceptible + total_infectious + total_recovered));
        */
    }
}

int check_int(const char *prompt)
{
    int input;
    while (true)
    {
        printf("%s", prompt);
        int result = scanf(" %d", &input);
        if (result == 1)
        {
            clear_input_line();
            return input;
        }
        if (result == EOF)
        {
            return -1;
        }
        printf("Invalid input, please type a whole number\n");
        clear_input_line();
    }
}

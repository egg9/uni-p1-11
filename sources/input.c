#include "../headers/input.h"

#include "utils.h"

bool InputFirstDay(stats_t *day_one_stats, stats_const_t *day_one_stats_const)
{ // Løsning med returtype struct, overvej void hvis stats_t kan være global og static
    // Tekst der introducerer programmet (evt. bare have det i main)
    // Lav en ny tom struct
    /*stats_t day_one_stats = (stats_t){};
    stats_const_t day_one_stats_const = (stats_const_t){};*/
    char buffer[64];
    bool error = true;
    // Input nye værdier på felterne
    printf("Input the value for the size of the susceptible group: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats->susceptible = str2double(buffer, &error);
        if (day_one_stats->susceptible < 0) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the value of the transmission rate as a decimal number: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->transmission_rate = str2double(buffer, &error);
        if (day_one_stats_const->transmission_rate < 0) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the value for the immunity waning time as a whole number \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->immunity_wane = str2int(buffer, &error);
        if (day_one_stats_const->immunity_wane < 1) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the value for the duration of the disease in whole days: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->duration = str2int(buffer, &error);
        if (day_one_stats_const->duration < 1) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);
    day_one_stats_const->recovery_rate = 1.0 / day_one_stats_const->duration;

    printf("\nInput the amount of starting infectious: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats->infectious = str2double(buffer, &error);
        if (day_one_stats->infectious < 1) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the travel rate: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->travel_rate = str2double(buffer, &error);
        if (day_one_stats_const->travel_rate < 0 || day_one_stats_const->travel_rate > 1) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the ICU capacity: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->ICU_beds_capacity = str2int(buffer, &error);
        if (day_one_stats_const->ICU_beds_capacity < 0) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nInput the rate of which cases become ICU critical [0.0 - 1.0]: \n");
    do
    {
        if (fgets(buffer, sizeof buffer, stdin) == NULL)
        {
            return false;
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        day_one_stats_const->ICU_cases = str2double(buffer, &error);
        if (day_one_stats_const->ICU_cases < 0 || day_one_stats_const->ICU_cases > 1) error = true; // new
        if (error)
        {
            printf("Invalid input, try again\n");
        }
    } while (error);

    printf("\nThe basic reproduction number is: %lf\n",
           day_one_stats_const->transmission_rate / (1.0 / day_one_stats_const->duration));

    return true; // Returnér den nye struct
}

int input_grid_size_x()
{
    char inp[11];
    bool error;

    printf("How wide should the city be: ");
    if (fgets(inp, sizeof(inp), stdin) == NULL)
    {
        fprintf(stderr, "An error occurred, operation cannot be performed\n");
        return 0;
    }
    else if (strchr(inp, '\n') == NULL)
    {
        fprintf(stderr, "Input too large, try again\n");
        clear_input_line();
        return 0;
    }

    return str2int(inp, &error); // Zero will be a non-valid value, so no need to check for error
}

int input_grid_size_y()
{
    char inp[11];
    bool error;

    printf("How high should the city be: ");
    if (fgets(inp, sizeof(inp), stdin) == NULL)
    {
        fprintf(stderr, "An error occurred, operation cannot be performed\n");
        return 0;
    }
    else if (strchr(inp, '\n') == NULL)
    {
        fprintf(stderr, "Input too large, try again\n");
        clear_input_line();
        return 0;
    }

    return str2int(inp, &error); // Zero will be a non-valid value, so no need to check for error
}

bool load_config(const char *path, int *x_size, int *y_size, stats_t *stats, stats_const_t *stats_const)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        return false;
    }

    // %*s reads the name and throws it away
    int values_read = fscanf(file, " %*s %d %*s %d %*s %lf %*s %lf %*s %lf %*s %d %*s %d %*s %lf %*s %d %*s %lf",
                             x_size, y_size,
                             &stats->susceptible, &stats->infectious,
                             &stats_const->transmission_rate, &stats_const->immunity_wane,
                             &stats_const->duration, &stats_const->travel_rate, &stats_const->ICU_beds_capacity, &stats_const->ICU_cases);
    fclose(file);

    if (!check_stats(*stats) || !check_stats_const(*stats_const))
    {
        fprintf(stderr, "Config invalid\n");
        return false;
    }

    return values_read == 10;
}

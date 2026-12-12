#include "snapshot.h"

static bool is_directory(const char *path)
{
#ifdef _WIN32
    DWORD attribs = GetFileAttributesA(path);
    return (attribs != INVALID_FILE_ATTRIBUTES && (attribs & FILE_ATTRIBUTE_DIRECTORY));
#else
    struct stat info;
    return (stat(path, &info) == 0 && S_ISDIR(info.st_mode));
#endif
}

// Makes sure that this path ends with an directory, either through creating the dir or finding it
// Can return false if the dir could not be found or created
static bool ensure_directory(const char *path)
{
    if (MKDIR(path) == 0)
    {
        return true; // Dir created
    }

    // Checks if a thing exits and then if this is an dir
    if (errno == EEXIST)
    {
        return is_directory(path);
    }

    return false; // Failed due to permission denied or something else
}

snapshot_t *initialize_snapshots()
{
    snapshot_t *snapshot = calloc(1, sizeof(snapshot_t));
    if (!snapshot)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct\n");
        return NULL;
    }

    struct snapshot_node_t *snapshot_node = calloc(1, sizeof(struct snapshot_node_t));
    if (!snapshot_node)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct\n");
        free(snapshot);
        return NULL;
    }

    snapshot->head = snapshot_node;
    snapshot->tail = snapshot_node;
    return snapshot;
}

bool create_snapshot(snapshot_t *linked_list, const grid_t *grid)
{
    if (grid == NULL || !check_grid(*grid) || linked_list == NULL)
        return false;

    struct snapshot_node_t *new_snapshot_node = calloc(1, sizeof(struct snapshot_node_t));
    if (!new_snapshot_node)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct\n");
        return false;
    }

    new_snapshot_node->grid = create_grid(grid->x_size, grid->y_size);
    if (!new_snapshot_node->grid)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct\n");
        free(new_snapshot_node);
        return false;
    }

    // Assinging values to the new snapshot
    memcpy(new_snapshot_node->grid->stats, grid->stats, grid->x_size * grid->y_size * sizeof(stats_t));
    memcpy(&new_snapshot_node->grid->stats_const, &grid->stats_const, sizeof(stats_const_t));

    // updating the parent struct
    linked_list->tail->next = new_snapshot_node;
    linked_list->tail = new_snapshot_node;

    return true;
}

bool generate_csv(char *path)
{
    if (path == NULL)
    {
        fprintf(stderr, "Did not recived correct input for generate_csv\n");
        return false;
    }

    printf("A CSV file will be created with todays date\n");

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    char file_path[CSV_FILE_PATH_PART_FULLSIZE];
    strcpy(file_path, "simulations/\0");
    strftime(file_path + CSV_FILE_PATH_PART_DIR, 20, "%Y-%m-%d_%H-%M-%S", t);
    strcpy(file_path + CSV_FILE_PATH_PART_EXTENSION, ".csv\0");

    printf("The file can be found at: %s\n", file_path);

    /*char absolute_path[1024] = "\0";
    if (getcwd(absolute_path, 1024) == NULL) {
        fprintf(stderr, "Could get the absulute path\n");
        return false;
    }*/
    if (!ensure_directory("simulations"))
    {
        fprintf(stderr, "The simulations folder is not there or can not be created at /simulations\n");
        return false;
    }

    FILE *fptr = fopen(file_path, "w");
    if (!fptr)
    {
        fprintf(stderr, "Could not create the CSV file\n");
        return false;
    }
    fprintf(fptr, "day, cell, susceptible, infectious, recovered, R_t, recovery_rate, transmission_rate, immunity_wane, duration, icu_beds, icu_cases, travel_rate\n");
    fclose(fptr);

    strcpy(path, file_path);
    return true;
}

bool create_record_csv(const snapshot_t *linked_list, const char *path)
{
    if (linked_list == NULL || path == NULL)
    {
        fprintf(stderr, "Did not recived correct input for create_record_csv\n");
        return false;
    }

    if (linked_list->head->next == NULL)
    {
        // fprintf(stderr, "Recived empty snapshots as input for create_record_csv\n");
        return true; // The snapshots is empty anyway
    }

    if (strlen(path) < 5 || strcmp(path + strlen(path) - 4, ".csv") != 0)
    {
        fprintf(stderr, "Illigal name\n");
        return false;
    }

    FILE *fptr = fopen(path, "a+");
    if (!fptr)
    {
        fprintf(stderr, "Could not open the CSV file\n");
        return false;
    }

    if (setvbuf(fptr, NULL, _IOFBF, 1024 * 1024) != 0)
    {
        fprintf(stderr, "Could not reserve a file buffer of 1 mb, fallback on default buffer\n");
    }

    // Tries to read the last saved day
    long day = get_last_saved_day(fptr)+1;

    char const_stats[512] = "\0";
    const struct snapshot_node_t *temp_snapshot_node_ptr = linked_list->head->next;
    for (; temp_snapshot_node_ptr != NULL; ++day)
    {
        snprintf(const_stats, sizeof(const_stats), "%.15lf, %.15lf, %d, %d, %d, %.15lf, %.15lf",
                 temp_snapshot_node_ptr->grid->stats_const.recovery_rate,     // =1/duration \gamma
                 temp_snapshot_node_ptr->grid->stats_const.transmission_rate, // \beta
                 temp_snapshot_node_ptr->grid->stats_const.immunity_wane,     // how long does immunity last \xi
                 temp_snapshot_node_ptr->grid->stats_const.duration,
                 temp_snapshot_node_ptr->grid->stats_const.ICU_beds_capacity,
                 temp_snapshot_node_ptr->grid->stats_const.ICU_cases,
                 temp_snapshot_node_ptr->grid->stats_const.travel_rate);

        for (long long j = (long long)temp_snapshot_node_ptr->grid->x_size * temp_snapshot_node_ptr->grid->y_size - 1;
             j >= 0; --j)
        {
            fprintf(fptr, "%ld, %I64d, %.15lf, %.15lf, %.15lf, %.15lf, %s\n",
                    day, // day
                    j,
                    temp_snapshot_node_ptr->grid->stats[j].susceptible, // totals
                    temp_snapshot_node_ptr->grid->stats[j].infectious,  // totals
                    temp_snapshot_node_ptr->grid->stats[j].recovered,   //
                    temp_snapshot_node_ptr->grid->stats[j].R_t, const_stats);
        }
        temp_snapshot_node_ptr = temp_snapshot_node_ptr->next;
    }

    fclose(fptr);

    return true;
}

bool empty_snapshots(snapshot_t *linked_list)
{
    if (linked_list == NULL || linked_list->head == NULL)
        return false;

    if (linked_list->head->next == NULL || linked_list->head == linked_list->tail)
    {
        // fprintf(stderr, "Recived empty snapshots as input for empty_snapshots\n");
        return true;
    }

    struct snapshot_node_t *temp_snapshot_head_ptr = linked_list->head->next;
    struct snapshot_node_t *temp_snapshot_node_next_ptr = NULL;

    while (temp_snapshot_head_ptr != NULL)
    {
        temp_snapshot_node_next_ptr = temp_snapshot_head_ptr->next;
        free_grid(temp_snapshot_head_ptr->grid);
        free(temp_snapshot_head_ptr);
        temp_snapshot_head_ptr = temp_snapshot_node_next_ptr;
    }

    linked_list->head->next = NULL;
    linked_list->tail = linked_list->head;

    return true;
}

bool free_snapshots(snapshot_t *linked_list)
{
    if (linked_list == NULL)
        return false;

    if (empty_snapshots(linked_list) == false)
    {
        fprintf(stderr, "failed to free snapshots\n");
        return false;
    }

    free(linked_list->head);
    free(linked_list);

    return true;
}

bool check_snapshot(snapshot_t linked_list)
{
    if (!linked_list.tail || !linked_list.tail->grid || !check_grid(*linked_list.tail->grid))
    {
        return false;
    }

    return true;
}

/**
 * Return the last saved day number else 0 if failed
 */
long get_last_saved_day(FILE *file)
{
    long pos_original = ftell(file);

    fseek(file, 0, SEEK_END);
    long pos = ftell(file) - 1;
    if (pos <= 0)
    {
        fseek(file, pos_original, SEEK_SET);
        return 0;
    }

    // Checks if a comma appeared
    bool comma = false;
    for (int ch = 0; pos >= 0; --pos)
    {
        fseek(file, pos, SEEK_SET);
        ch = fgetc(file);
        if (ch == ',')
        {
            comma = true;
        }
        else if (ch == '\n' && comma)
        {
            char buffer[1024] = "\0";
            if (fgets(buffer, sizeof(buffer), file) == NULL)
            {
                fseek(file, pos_original, SEEK_SET);
                return 0;
            }

            bool error = false;
            long day = str2long(buffer, &error);

            fseek(file, pos_original, SEEK_SET);
            return (error) ? 0 : day;
        }
    }

    fseek(file, pos_original, SEEK_SET);
    return 0;
}
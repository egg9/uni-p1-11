#include "snapshot.h"

snapshot_t *initialize_snapshot(grid_t grid)
{
    if (!check_grid(grid))
        return NULL;

    snapshot_t *snapshot = calloc(1, sizeof(snapshot_t));
    if (!snapshot)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct");
        free(snapshot);
        exit(1);
        return NULL;
    }

    struct snapshot_node_t *snapshot_node = calloc(1, sizeof(struct snapshot_node_t));
    if (!snapshot_node)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct");
        free(snapshot);
        free(snapshot_node);
        exit(1);
        return NULL;
    }

    snapshot_node->grid = grid;
    snapshot_node->grid.stats = calloc(1, grid.x_size * grid.y_size * sizeof(stats_t));
    memcpy(snapshot_node->grid.stats, grid.stats, grid.x_size * grid.y_size * sizeof(stats_t));

    snapshot->head = snapshot_node;
    snapshot->tail = snapshot_node;
    return snapshot;
}

bool create_snapshot(snapshot_t *linked_list, grid_t grid)
{
    if (!check_grid(grid) ||
        linked_list == NULL)
        return false;

    struct snapshot_node_t *new_snapshot_node = calloc(1, sizeof(struct snapshot_node_t));
    if (!new_snapshot_node)
    {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct");
        exit(1);
        return false;
    }

    // Assinging values to the new snapshot
    new_snapshot_node->grid = grid;
    new_snapshot_node->grid.stats = calloc(1, grid.x_size * grid.y_size * sizeof(stats_t));
    if (!new_snapshot_node->grid.stats) {
        fprintf(stderr, "Can't reserve enough space for the snapshot struct");
        exit(1);
        return false;
    }
    memcpy(new_snapshot_node->grid.stats, grid.stats, grid.x_size * grid.y_size * sizeof(stats_t));

    // updating the parent struct
    linked_list->tail->next = new_snapshot_node;
    linked_list->tail = new_snapshot_node;

    return true;
}

bool generate_csv(const snapshot_t *linked_list, char *path)
{
    if (linked_list == NULL)
        return false;

    FILE *fptr;

    if (strlen(path) == CSV_FILE_PATH_PART_FULLSIZE - 1 &&
        strcmp(path + strlen(path) - 4, ".csv") == 0)
    {
        fptr = fopen(path, "w");
        if (!fptr)
        {
            return false;
        }
    }
    else
    {
        printf("A CSV file will be created with todays date\n");

        time_t now = time(NULL);
        struct tm *t = localtime(&now);

        char file_path[CSV_FILE_PATH_PART_FULLSIZE] = "simulations/";
        strftime(file_path + CSV_FILE_PATH_PART_DIR, 20, "%Y-%m-%d_%H-%M-%S", t);
        strcat(file_path + CSV_FILE_PATH_PART_EXTENSION, ".csv\0");

        if (path)
            memcpy(path, file_path, CSV_FILE_PATH_PART_FULLSIZE);
        printf("The file can be found at: %s\n", file_path);

        fptr = fopen(file_path, "w");
        if (!fptr)
        {
            return false;
        }
    }

    const struct snapshot_node_t *temp_snapshot_node_ptr = linked_list->head;
    fprintf(fptr, "day, cell, susceptible, infectious, recovered, recovery_rate, transmission_rate, immunity_wane, duration, R_t\n");

    int day = 0;
    for (; temp_snapshot_node_ptr != NULL; ++day)
    {
        for (long long j = temp_snapshot_node_ptr->grid.x_size * temp_snapshot_node_ptr->grid.y_size -1; j >= 0; --j)
        {

            fprintf(fptr, "%d, %lld, %.15lf, %.15lf, %.15lf, %.15lf, %.15lf, %.15lf, %d, %.15lf\n",
                    day, // day
                    j,
                    temp_snapshot_node_ptr->grid.stats[j].susceptible,          //
                    temp_snapshot_node_ptr->grid.stats[j].infectious,           // totals
                    temp_snapshot_node_ptr->grid.stats[j].recovered,            // totals
                                                                                //
                    temp_snapshot_node_ptr->grid.stats_const.recovery_rate,     // =1/duration \gamma
                    temp_snapshot_node_ptr->grid.stats_const.transmission_rate, // \beta
                    temp_snapshot_node_ptr->grid.stats_const.immunity_wane,     // how long does immunity last \xi
                                                                                //
                    temp_snapshot_node_ptr->grid.stats_const.duration,          // const how many days a person is sick
                    temp_snapshot_node_ptr->grid.stats[j].R_t);
        }
        temp_snapshot_node_ptr = temp_snapshot_node_ptr->next;
    }

    fclose(fptr);

    return true;
}

bool free_snapshots(snapshot_t *linked_list)
{
    if (linked_list == NULL)
        return false;

    struct snapshot_node_t *temp_snapshot_node_ptr = linked_list->head;

    while (temp_snapshot_node_ptr != NULL)
    {
        temp_snapshot_node_ptr = linked_list->head->next;
        free(linked_list->head);
        linked_list->head = temp_snapshot_node_ptr;
    }

    return true;
}

bool check_snapshot(snapshot_t linked_list)
{
    if (check_grid(linked_list.tail->grid))
    {
        return true;
    }
    return false;
}
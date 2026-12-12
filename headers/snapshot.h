#ifndef SNAPSHOT_H
#define SNAPSHOT_H

#include "variables.h"
#include "grid.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>

#ifdef _WIN32
    #include <direct.h>
    #include <windows.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/types.h>
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif



struct snapshot_node_t
{
    grid_t *grid;
    struct snapshot_node_t *next;
};

typedef struct
{
    struct snapshot_node_t *head;
    struct snapshot_node_t *tail;
} snapshot_t;

snapshot_t *initialize_snapshots();
bool create_snapshot(snapshot_t *linked_list, const grid_t *grid);

#define CSV_FILE_PATH_PART_DIR 12
#define CSV_FILE_PATH_PART_EXTENSION 31
#define CSV_FILE_PATH_PART_FULLSIZE 36
bool generate_csv(char *path);
bool create_record_csv(const snapshot_t *linked_list, const char *path);

bool empty_snapshots(snapshot_t *linked_list);
bool free_snapshots(snapshot_t *linked_list);
bool check_snapshot(const snapshot_t linked_list);

long get_last_saved_day(FILE *file);

#endif
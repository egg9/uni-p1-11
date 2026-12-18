#ifndef MENU_H
#define MENU_H

#include "snapshot.h"
#include "python_call.h"
#include "calculations.h"
#include "utils.h"

enum menu_option
{
    MENU_SKIP_DAYS = 1,
    MENU_ADD_RESTRICTION = 2,
    MENU_SELECT_CELL = 3,
    MENU_EXIT = 4
};

void print_menu(void);
void skip_days(snapshot_t *snapshot, grid_t *town);
int check_int(const char *prompt);

#endif

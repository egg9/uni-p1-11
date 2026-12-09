#include "snapshot.h"
#include "python_call.h"
#include "calculations.h"
#include "utils.h"

enum menu_option
{
    MENU_SKIP_DAYS = 1,
    MENU_ADD_RESTRICTION = 2,
    MENU_SELECT_CELL = 3,
    MENU_SAVE_CSV = 4,
    MENU_EXIT = 5
};

void print_menu(void);
void skip_days(snapshot_t *snapshot, const grid_t *town);
int check_int(const char *prompt);
void clear_input_line(void);
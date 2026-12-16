#ifndef PROJECT1_RESTRICTIONS_H
#define PROJECT1_RESTRICTIONS_H

#include <stdbool.h>
#include <stdio.h>
#include "variables.h"
#include "grid.h"
#include <ctype.h>
#include "utils.h"
#include <stdlib.h>
#include <time.h>

typedef enum live
{
    ACTIVE,
    INACTIVE
} live_e;
extern live_e state[4];
void set_restrictions(grid_t* town, char answer);
void face_mask(grid_t* town, bool on);
void educational_institution(grid_t* town, bool on);
void public_places(grid_t* town, bool on);
void flights(grid_t* town, bool on);


#endif //PROJECT1_RESTRICTIONS_H

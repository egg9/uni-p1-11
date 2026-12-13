#include "variables.h"



bool check_stats(const stats_t src)
{
    // clang-format off
    if (src.susceptible < 0)         return false;
    if (src.infectious < 0)          return false;
    if (src.recovered < 0)           return false;
    if (src.R_t < 0)                 return false;
    // clang-format on
    return true;
}
bool check_stats_const(const stats_const_t src){
    // clang-format off
    if (src.travel_rate < 0)   return false;
    if (src.recovery_rate < 0)   return false;
    if (src.transmission_rate < 0)   return false;
    if (src.immunity_wane < 1)       return false;
    if (src.duration < 1)            return false;
    if (src.ICU_beds_capacity < 0)   return false;
    if (src.ICU_cases < 0)           return false;
    // clang-format on
    return true;
}



bool update_stats(stats_t *dst, const stats_t src)
{
    if (!check_stats(src))
        return false;

    // clang-format off
    if (src.susceptible != EMPTY)        dst->susceptible = src.susceptible;
    if (src.infectious != EMPTY)         dst->infectious = src.infectious;
    if (src.recovered != EMPTY)          dst->recovered = src.recovered;
    if (src.R_t != EMPTY)                dst->R_t = src.R_t;
    // clang-format on

    return true;
}


void zero_stats(stats_t *dst, const stats_t src)
{
    // clang-format off
    if (src.susceptible == OVERRIDE)        dst->susceptible = 0;
    if (src.infectious == OVERRIDE)         dst->infectious = 0;
    if (src.recovered == OVERRIDE)          dst->recovered = 0;
    if (src.R_t == OVERRIDE)                dst->R_t = 0;
    // clang-format on
}





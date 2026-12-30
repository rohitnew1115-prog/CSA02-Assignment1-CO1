#ifndef WATER_BILLING_H
#define WATER_BILLING_H
#include <stddef.h>
#include "../task3/config.h"
typedef struct {
    unsigned previous,current;
    int connection,period,rollover;
} Reading;
/* Returns NULL on success, otherwise a rejection reason. */
static const char *calculate(Reading r, unsigned *units, int64_t *bill) {
    if(r.previous>=METER_MODULUS || r.current>=METER_MODULUS) return "meter range";
    if(r.connection<0 || r.connection>1) return "connection";
    if(r.period<0 || r.period>1) return "period";
    if(r.rollover<0 || r.rollover>1) return "rollover flag";
    if(r.current<r.previous && !r.rollover) return "decreasing reading";
    if(r.current>=r.previous && r.rollover) return "ambiguous rollover";
    *units=r.current>=r.previous ? r.current-r.previous :
        (METER_MODULUS-r.previous)+r.current;
    unsigned a=*units<FIRST_LIMIT?*units:FIRST_LIMIT;
    unsigned rest=*units-a;
    unsigned b=rest<(SECOND_LIMIT-FIRST_LIMIT)?rest:(SECOND_LIMIT-FIRST_LIMIT);
    unsigned c=rest-b;
    int64_t usage=a*RATE_PAISE[0]+b*RATE_PAISE[1]+c*RATE_PAISE[2];
    if(r.connection==COMMERCIAL) usage*=2;
    if(r.period==PEAK) usage=usage*120/100;
    *bill=SERVICE_FEE_PAISE+usage;
    return NULL;
}
#endif

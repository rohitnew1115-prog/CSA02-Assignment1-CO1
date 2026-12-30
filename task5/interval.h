#ifndef WATER_INTERVAL_H
#define WATER_INTERVAL_H
#include "../task4/billing.h"

/* Local civil minutes. Each interval is at most one day. */
typedef struct {
    unsigned previous, current;
    int connection, rollover;
    unsigned start_minute, duration_minutes;
} IntervalReading;

/* Split at 08:00 and 18:00. Slabs accumulate across the interval. */
static const char *calculate_interval(IntervalReading r, int64_t *total) {
    if (r.start_minute >= 1440 || r.duration_minutes == 0 ||
        r.duration_minutes > 1440) return "interval range";
    Reading base={r.previous,r.current,r.connection,OFF_PEAK,r.rollover};
    unsigned units=0; int64_t unused=0;
    const char *reason=calculate(base,&units,&unused);
    if (reason) return reason;
    unsigned elapsed=0, allocated=0;
    *total=SERVICE_FEE_PAISE;
    while (elapsed < r.duration_minutes) {
        unsigned minute=(r.start_minute+elapsed)%1440;
        int period=(minute>=480 && minute<1080)?PEAK:OFF_PEAK;
        unsigned until=minute<480?480-minute:
            minute<1080?1080-minute:1440-minute;
        unsigned span=r.duration_minutes-elapsed;
        if (span>until) span=until;
        unsigned next_elapsed=elapsed+span;
        /* Cumulative allocation preserves all whole units at the end. */
        unsigned next=(unsigned)((uint64_t)units*next_elapsed/r.duration_minutes);
        Reading lower={0,allocated,r.connection,period,0};
        Reading upper={0,next,r.connection,period,0};
        unsigned ignored=0; int64_t low_bill=0,high_bill=0;
        reason=calculate(lower,&ignored,&low_bill);
        if (reason) return reason;
        reason=calculate(upper,&ignored,&high_bill);
        if (reason) return reason;
        *total+=high_bill-low_bill;
        allocated=next; elapsed=next_elapsed;
    }
    return NULL;
}
#endif

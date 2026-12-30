#include "interval.h"
/* Freestanding test entry points for the WebAssembly evidence build. */
__attribute__((export_name("calculate_test")))
int64_t calculate_test(unsigned previous,unsigned current,int connection,
    int rollover,unsigned start,unsigned duration) {
    IntervalReading r={previous,current,connection,rollover,start,duration};
    int64_t bill=0;
    return calculate_interval(r,&bill)?-1:bill;
}
__attribute__((export_name("reason_test")))
const char *reason_test(unsigned previous,unsigned current,int connection,
    int rollover,unsigned start,unsigned duration) {
    IntervalReading r={previous,current,connection,rollover,start,duration};
    int64_t bill=0;
    return calculate_interval(r,&bill);
}
__attribute__((export_name("base_test")))
int64_t base_test(unsigned previous,unsigned current,int connection,int period,int rollover) {
    Reading r={previous,current,connection,period,rollover};
    unsigned units=0; int64_t bill=0;
    return calculate(r,&units,&bill)?-1:bill;
}

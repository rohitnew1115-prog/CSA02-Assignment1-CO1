#include <stdio.h>
#include "interval.h"
typedef struct { IntervalReading r; const char *label; int64_t expected; } Test;
int main(void) {
    const Test tests[]={
        {{0,0,0,0,0,60},"zero",5000},
        {{0,10,0,0,0,60},"first boundary off-peak",6000},
        {{0,11,0,0,0,60},"above first",6150},
        {{0,20,0,0,0,60},"second boundary",7500},
        {{0,21,0,0,0,60},"above second",7700},
        {{0,10,0,0,480,60},"peak",6200},
        {{0,10,0,0,450,60},"cross morning",6100},
        {{0,10,0,0,1050,60},"cross evening",6100},
        {{0,10,0,0,1410,60},"midnight",6000},
        {{99998,3,0,1,0,60},"rollover",5500},
        {{10,5,0,0,0,60},"decreasing",-1},
        {{0,100000,0,0,0,60},"meter range",-1},
        {{0,10,2,0,0,60},"connection",-1},
        {{0,10,0,1,0,60},"ambiguous rollover",-1},
        {{0,10,0,0,1440,60},"start range",-1},
        {{0,10,0,0,0,0},"zero duration",-1},
        {{0,10,0,0,0,1441},"long duration",-1}
    };
    unsigned processed=0,rejected=0,failures=0;
    for(unsigned i=0;i<sizeof tests/sizeof *tests;i++) {
        int64_t bill=0;
        const char *reason=calculate_interval(tests[i].r,&bill);
        int pass=reason?tests[i].expected==-1:bill==tests[i].expected;
        if(reason) ++rejected; else ++processed;
        if(!pass) ++failures;
        printf("%s | %s | ",tests[i].label,pass?"PASS":"FAIL");
        if(reason) printf("rejected: %s\n",reason);
        else printf("%lld paise\n",(long long)bill);
    }
    for(unsigned i=0;i<100000;i++) {
        IntervalReading r={0,i%100,0,0,450,60}; int64_t bill=0;
        const char *reason=calculate_interval(r,&bill);
        if(reason) { ++rejected; ++failures; } else ++processed;
    }
    printf("processed=%u rejected=%u failures=%u\n",processed,rejected,failures);
    return failures?1:0;
}

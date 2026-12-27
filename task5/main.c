#include <stdio.h>
#include "../task4/billing.h"
typedef struct { Reading input; const char *label; int64_t expected; } Case;
int main(void) {
    const Case tests[]={
        {{0,0,0,0,0},"zero",5000},
        {{0,9,0,0,0},"below first",5900},
        {{0,10,0,0,0},"first boundary",6000},
        {{0,11,0,0,0},"above first",6150},
        {{0,19,0,0,0},"below second",7350},
        {{0,20,0,0,0},"second boundary",7500},
        {{0,21,0,0,0},"above second",7700},
        {{99998,3,0,0,1},"rollover",5500},
        {{10,5,0,0,0},"decreasing",-1},
        {{100000,3,0,0,1},"meter range",-1},
        {{0,10,2,0,0},"bad connection",-1},
        {{0,10,0,2,0},"bad period",-1},
        {{0,10,1,1,0},"commercial peak",7400},
        {{0,10,0,0,1},"ambiguous rollover",-1}
    };
    unsigned processed=0,rejected=0,failures=0;
    for(unsigned i=0;i<sizeof tests/sizeof *tests;i++) {
        unsigned units=0; int64_t bill=0;
        const char *reason=calculate(tests[i].input,&units,&bill);
        if(reason) ++rejected; else ++processed;
        int pass=reason?tests[i].expected==-1:bill==tests[i].expected;
        if(!pass) ++failures;
        printf("%s: %s ",tests[i].label,pass?"PASS":"FAIL");
        if(reason) printf("rejected (%s)\n",reason);
        else printf("%lld paise\n",(long long)bill);
    }
    unsigned units; int64_t bill;
    for(unsigned i=0;i<100000;i++) {
        Reading r={0,i%100,0,(int)(i%2),0};
        const char *reason=calculate(r,&units,&bill);
        if(reason) ++rejected; else ++processed;
    }
    printf("processed=%u rejected=%u failures=%u\n",processed,rejected,failures);
    return failures?1:0;
}

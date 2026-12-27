#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include "billing.h"
int main(void) {
    char line[256];
    puts("Enter previous current connection period rollover (space separated).");
    if(!fgets(line,sizeof line,stdin)) return 1;
    long v[5]; char *p=line,*end;
    for(int i=0;i<5;i++) {
        while(isspace((unsigned char)*p)) ++p;
        v[i]=strtol(p,&end,10);
        if(end==p || v[i]<0 || v[i]>INT_MAX || (*end && !isspace((unsigned char)*end))) {
            puts("Rejected: invalid input"); return 1;
        }
        p=end;
    }
    while(isspace((unsigned char)*p)) ++p;
    if(*p) { puts("Rejected: extra input"); return 1; }
    Reading r={(unsigned)v[0],(unsigned)v[1],(int)v[2],(int)v[3],(int)v[4]};
    unsigned units; int64_t bill;
    const char *reason=calculate(r,&units,&bill);
    if(reason) { printf("Rejected: %s\n",reason); return 1; }
    printf("Units=%u Bill=%lld paise\n",units,(long long)bill);
    return 0;
}

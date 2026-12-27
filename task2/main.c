#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
int main(void) {
    printf("sizeof int=%zu unsigned=%zu int64_t=%zu float=%zu double=%zu\n",
        sizeof(int),sizeof(unsigned),sizeof(int64_t),sizeof(float),sizeof(double));
    printf("INT_MIN=%d INT_MAX=%d UINT_MAX=%u FLT_DIG=%d DBL_DIG=%d\n",
        INT_MIN,INT_MAX,UINT_MAX,FLT_DIG,DBL_DIG);
    double sum=0;
    for(int i=0;i<10;i++) sum+=0.1;
    printf("ten additions of 0.1 = %.17g; integer paise = %d\n",sum,10*10);
    unsigned previous=99998u,current=3u,modulus=100000u;
    unsigned usage=current>=previous?current-previous:(modulus-previous)+current;
    printf("rollover usage=%u\n",usage);
    return 0;
}

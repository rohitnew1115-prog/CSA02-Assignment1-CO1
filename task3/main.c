#include <stdio.h>
#include "config.h"
int main(void) {
    int64_t bill=SERVICE_FEE_PAISE+10*RATE_PAISE[0];
    printf("10 units, domestic off-peak: %lld paise\n",(long long)bill);
#ifdef DEBUG
    printf("Service fee: %lld paise\n",(long long)SERVICE_FEE_PAISE);
#endif
    return 0;
}

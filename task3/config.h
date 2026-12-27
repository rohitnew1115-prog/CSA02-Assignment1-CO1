#ifndef WATER_CONFIG_H
#define WATER_CONFIG_H
#include <stdint.h>
#ifndef SERVICE_FEE_PAISE
#define SERVICE_FEE_PAISE 5000LL
#endif
#define METER_MODULUS 100000u
#define FIRST_LIMIT 10u
#define SECOND_LIMIT 20u
enum Connection { DOMESTIC=0, COMMERCIAL=1 };
enum Period { OFF_PEAK=0, PEAK=1 };
static const int64_t RATE_PAISE[] = {100,150,200};
#endif

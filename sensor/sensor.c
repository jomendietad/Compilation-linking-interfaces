#include "sensor.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void sensor_init(void) {
    srand(time(NULL));
}

double sensor_read(void) {
    return (double)rand() / RAND_MAX * 100.0;
}

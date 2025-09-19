#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include "../sensor/sensor.h"
#include "../actuators/led_actuator.h"
#include "../actuators/buzzer_actuator.h"

#define THRESHOLD 50.0
#define SAMPLE_PERIOD_MS 100

long get_monotonic_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int main() {
    sensor_init();

    long buzzer_off_time = -1;
    long led_off_time = -1;

    printf("Timestamp (ms), Sensor Value, LED State, Buzzer State\n");

    while (1) {
        long current_time = get_monotonic_time_ms();
        double sensor_value = sensor_read();

        if (sensor_value >= THRESHOLD) {
            led_actuator.activate(NULL);
            buzzer_actuator.activate(NULL);
            buzzer_off_time = -1; // Cancel timers
            led_off_time = -1;
        } else {
            if (buzzer_actuator.status(NULL) && buzzer_off_time == -1) {
                buzzer_off_time = current_time + 1000;
            }
            if (led_actuator.status(NULL) && led_off_time == -1) {
                led_off_time = current_time + 5000;
            }
        }

        if (buzzer_off_time != -1 && current_time >= buzzer_off_time) {
            buzzer_actuator.deactivate(NULL);
            buzzer_off_time = -1;
        }

        if (led_off_time != -1 && current_time >= led_off_time) {
            led_actuator.deactivate(NULL);
            led_off_time = -1;
        }

        printf("%ld, %.2f, %d, %d\n",
               current_time,
               sensor_value,
               led_actuator.status(NULL),
               buzzer_actuator.status(NULL));

        usleep(SAMPLE_PERIOD_MS * 1000);
    }

    return 0;
}

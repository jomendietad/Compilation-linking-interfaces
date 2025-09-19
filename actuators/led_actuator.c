#include "led_actuator.h"
#include <stdio.h>
#include <stdbool.h>

static bool led_state = false;

void led_activate(void *params) {
    printf("LED activated\n");
    led_state = true;
}

void led_deactivate(void *params) {
    printf("LED deactivated\n");
    led_state = false;
}

bool led_status(void *params) {
    return led_state;
}

actuator_t led_actuator = {
    .activate = led_activate,
    .deactivate = led_deactivate,
    .status = led_status,
    .params = NULL
};

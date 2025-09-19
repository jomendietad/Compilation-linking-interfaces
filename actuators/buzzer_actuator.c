#include "buzzer_actuator.h"
#include <stdio.h>
#include <stdbool.h>

static bool buzzer_state = false;

void buzzer_activate(void *params) {
    printf("Buzzer activated\n");
    buzzer_state = true;
}

void buzzer_deactivate(void *params) {
    printf("Buzzer deactivated\n");
    buzzer_state = false;
}

bool buzzer_status(void *params) {
    return buzzer_state;
}

actuator_t buzzer_actuator = {
    .activate = buzzer_activate,
    .deactivate = buzzer_deactivate,
    .status = buzzer_status,
    .params = NULL
};

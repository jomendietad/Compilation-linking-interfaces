#ifndef ACTUATOR_H
#define ACTUATOR_H

#include <stdbool.h>

typedef struct actuator_t {
    void (*activate)(void *params);
    void (*deactivate)(void *params);
    bool (*status)(void *params);
    void *params;
} actuator_t;

#endif // ACTUATOR_H

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
INCLUDES = -I./sensor -I./actuators
LDFLAGS = -lrt

SRCS = controller/ctl.c sensor/sensor.c actuators/led_actuator.c actuators/buzzer_actuator.c
OBJS = $(SRCS:.c=.o)

TARGET64 = ctl64
TARGET32 = ctl32

.PHONY: all clean ctl64 ctl32

all: $(TARGET64)

ctl64: CFLAGS += -m64
ctl64: $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $(TARGET64) $(OBJS) $(LDFLAGS)

ctl32: CFLAGS += -m32
ctl32: $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $(TARGET32) $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET64) $(TARGET32)

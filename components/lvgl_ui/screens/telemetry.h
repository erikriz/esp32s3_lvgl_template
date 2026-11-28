#pragma once
#include <stdbool.h>
#include <stdint.h>
#define TELEMETRY_POINTS 120
#define TELEMETRY_ALERTS 10
typedef enum { TELEMETRY_NORMAL, TELEMETRY_WARNING, TELEMETRY_CRITICAL, TELEMETRY_UNAVAILABLE } telemetry_level_t;
typedef struct { int32_t centi; uint64_t uptime_ms; uint32_t sequence; } telemetry_sample_t;
typedef struct { int32_t centi; uint64_t uptime_ms; telemetry_level_t level; } telemetry_alert_t;
void telemetry_init(void);
void telemetry_assert_ui_context(void);
void telemetry_accept(int32_t centi, uint64_t uptime_ms);
void telemetry_sensor_error(void);
void telemetry_set_threshold(int degrees);
void telemetry_step(uint64_t now_ms);
int telemetry_threshold(void);
telemetry_level_t telemetry_level(void);
bool telemetry_available(void);
unsigned telemetry_count(void);
unsigned telemetry_alert_count(void);
uint32_t telemetry_sequence(void);
uint32_t telemetry_revision(void);
bool telemetry_sample(unsigned oldest_index, telemetry_sample_t *sample);
bool telemetry_alert(unsigned oldest_index, telemetry_alert_t *alert);
bool telemetry_statistics(int32_t *minimum, int32_t *maximum, double *average);

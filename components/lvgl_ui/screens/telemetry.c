#include "telemetry.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static TaskHandle_t owner;
static telemetry_sample_t samples[TELEMETRY_POINTS];
static telemetry_alert_t alerts[TELEMETRY_ALERTS];
static unsigned count, next, alert_count, alert_next;
static uint32_t sequence, revision;
static int threshold = 55, pending_threshold = 55;
static bool available;
static telemetry_level_t level = TELEMETRY_UNAVAILABLE;
void telemetry_assert_ui_context(void) { configASSERT(owner && xTaskGetCurrentTaskHandle() == owner); }
void telemetry_init(void)
{
    owner = xTaskGetCurrentTaskHandle();
    count = next = alert_count = alert_next = sequence = revision = 0;
    threshold = pending_threshold = 55;
    available = false;
    level = TELEMETRY_UNAVAILABLE;
}
static void evaluate(uint64_t now_ms)
{
    telemetry_level_t updated = TELEMETRY_UNAVAILABLE;
    if (available) {
        int32_t value = samples[(next + TELEMETRY_POINTS - 1) % TELEMETRY_POINTS].centi;
        updated = value >= (threshold + 15) * 100 ? TELEMETRY_CRITICAL :
                  value >= threshold * 100 ? TELEMETRY_WARNING : TELEMETRY_NORMAL;
        if (updated != level && updated != TELEMETRY_NORMAL) {
            alerts[alert_next] = (telemetry_alert_t){.centi=value,.uptime_ms=now_ms,.level=updated};
            alert_next = (alert_next + 1) % TELEMETRY_ALERTS;
            if (alert_count < TELEMETRY_ALERTS) alert_count++;
        }
    }
    level = updated;
}
void telemetry_accept(int32_t centi, uint64_t uptime_ms)
{
    telemetry_assert_ui_context();
    if (centi < -4000 || centi > 12500) { telemetry_sensor_error(); return; }
    samples[next] = (telemetry_sample_t){.centi=centi,.uptime_ms=uptime_ms,.sequence=++sequence};
    next = (next + 1) % TELEMETRY_POINTS;
    if (count < TELEMETRY_POINTS) count++;
    available = true;
    evaluate(uptime_ms);
    revision++;
}
void telemetry_sensor_error(void)
{
    telemetry_assert_ui_context();
    available = false;
    level = TELEMETRY_UNAVAILABLE;
    revision++;
}
void telemetry_set_threshold(int degrees)
{
    telemetry_assert_ui_context();
    pending_threshold = degrees < 30 ? 30 : degrees > 85 ? 85 : degrees;
}
void telemetry_step(uint64_t now_ms)
{
    telemetry_assert_ui_context();
    if (pending_threshold != threshold) {
        threshold = pending_threshold;
        evaluate(now_ms);
        revision++;
    }
}
int telemetry_threshold(void) { return pending_threshold; }
telemetry_level_t telemetry_level(void) { return level; }
bool telemetry_available(void) { return available; }
unsigned telemetry_count(void) { return count; }
unsigned telemetry_alert_count(void) { return alert_count; }
uint32_t telemetry_sequence(void) { return sequence; }
uint32_t telemetry_revision(void) { return revision; }
bool telemetry_sample(unsigned index, telemetry_sample_t *sample)
{
    if (!sample || index >= count) return false;
    *sample = samples[(next + TELEMETRY_POINTS - count + index) % TELEMETRY_POINTS];
    return true;
}
bool telemetry_alert(unsigned index, telemetry_alert_t *alert)
{
    if (!alert || index >= alert_count) return false;
    *alert = alerts[(alert_next + TELEMETRY_ALERTS - alert_count + index) % TELEMETRY_ALERTS];
    return true;
}
bool telemetry_statistics(int32_t *minimum, int32_t *maximum, double *average)
{
    if (!count || !minimum || !maximum || !average) return false;
    int64_t sum = 0;
    *minimum = INT32_MAX; *maximum = INT32_MIN;
    for (unsigned i=0; i<count; ++i) {
        telemetry_sample_t sample;
        telemetry_sample(i,&sample);
        if (sample.centi < *minimum) *minimum = sample.centi;
        if (sample.centi > *maximum) *maximum = sample.centi;
        sum += sample.centi;
    }
    *average = (double)sum / count;
    return true;
}

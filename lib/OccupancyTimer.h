#ifndef OCCUPANCY_TIMER
#define OCCUPANCY_TIMER

#include "occupancy.h"

#include <Arduino.h>
#include "pitches.h"

constexpr uint8_t BUZZER_PIN = 27;

const unsigned long 
	DEFAULT_SIT_TIME = 45*60*1000, 
	DEFAULT_STAND_TIME = 2*60*1000;

struct BuzzerPattern {
	uint16_t on_ms;
	uint16_t off_ms;
};

struct BuzzerJingle {
	const uint16_t *frequency;
	const uint16_t *duration_ms;
	size_t num_notes; /* the arrays are passed as pointers, so the length has to be stored */
};

const BuzzerPattern ALARM_PATTERN{250, 250};

										/*    ha            ppy      birth    day         */
const uint16_t sit_ok_jingle_frequencies[] = {NOTE_C5, 0,   NOTE_C5, NOTE_D5, NOTE_C5};
const uint16_t sit_ok_jingle_duration_ms[] = {250,     250, 250,     750,     250};
const BuzzerJingle SIT_OK_JINGLE{sit_ok_jingle_frequencies, sit_ok_jingle_duration_ms,
	sizeof(sit_ok_jingle_frequencies) / sizeof(sit_ok_jingle_frequencies[0])};

class OccupancyTimer {
private:
	static OccupancyDetector *detector;
	static unsigned long last_tick;
	static bool sat_too_long_alarm;

	static unsigned long sit_time_limit;
	static unsigned long stand_time_limit;
	static unsigned long total_stand_time;
	static unsigned long total_sit_time;

	static const BuzzerPattern *alarm_pattern;
	static const BuzzerJingle *alarm_jingle;
	static TaskHandle_t handle;

	static void play_jingle();
	static void start_alarm(TaskHandle_t &);
	static void stop_alarm(TaskHandle_t &);
public:
	static void Init(OccupancyDetector *, const BuzzerPattern * = NULL, const BuzzerJingle * = NULL);
	static void Tick();
};

#endif
#include "../lib/OccupancyTimer.h"

OccupancyDetector *OccupancyTimer::detector = NULL;

unsigned long OccupancyTimer::last_tick = millis();
bool OccupancyTimer::sat_too_long_alarm = false;

unsigned long OccupancyTimer::sit_time_limit = DEFAULT_SIT_TIME;
unsigned long OccupancyTimer::stand_time_limit = DEFAULT_STAND_TIME;
unsigned long OccupancyTimer::total_sit_time = 0;
unsigned long OccupancyTimer::total_stand_time = 0;

const BuzzerPattern *OccupancyTimer::alarm_pattern = &ALARM_PATTERN;
const BuzzerJingle *OccupancyTimer::alarm_jingle = NULL;
TaskHandle_t OccupancyTimer::handle = NULL;

void jingle(void *arg) {
	BuzzerJingle *jingle = (BuzzerJingle *)arg;
	pinMode(BUZZER_PIN, OUTPUT);

	size_t num_notes = sizeof(jingle->frequency) / sizeof(jingle->frequency[0]);

	for(int i = 0; i < num_notes; i++) {
		if(jingle->frequency[i] == 0) {
			noTone(BUZZER_PIN);
		} else {
			tone(BUZZER_PIN, jingle->frequency[i]);
		}

		vTaskDelay(pdMS_TO_TICKS(jingle->duration_ms[i]));
	}
	noTone(BUZZER_PIN);
	vTaskDelete(NULL);
}

void alarm(void *arg) {
	BuzzerPattern *pattern = (BuzzerPattern *)arg;
	pinMode(BUZZER_PIN, OUTPUT);

	bool buzzer_on = false;
	while(true) {
		if(buzzer_on) {
			noTone(BUZZER_PIN);
			vTaskDelay(pdMS_TO_TICKS(pattern->off_ms));
		} else {
			tone(BUZZER_PIN, 800);
			vTaskDelay(pdMS_TO_TICKS(pattern->on_ms));
		}
		buzzer_on = !buzzer_on;
	}
}

void OccupancyTimer::play_jingle() {
	xTaskCreate(jingle, "jingle", 2048, (void *)OccupancyTimer::alarm_jingle, 1, NULL);
}

void OccupancyTimer::start_alarm(TaskHandle_t &handle) {
	if(handle == NULL) {
		xTaskCreate(alarm, "alarm", 2048, (void *)OccupancyTimer::alarm_pattern, 1, &handle);
	}
}

void OccupancyTimer::stop_alarm(TaskHandle_t &handle) {
	if(handle != NULL) {
		vTaskDelete(handle);
		handle = NULL;
	
		noTone(BUZZER_PIN);
	}
}

/* occupied() == is sitting */
void OccupancyTimer::Tick() {
	if(alarm_pattern != NULL) { /* cursed error handler */
		if(detector != NULL) {
			unsigned long now = millis();
			unsigned long delta = now - last_tick;
			last_tick = now;

			if(detector->occupied()) { /* user is sitting */
				total_sit_time += delta;
				
				if(!sat_too_long_alarm) {
					total_stand_time = 0; /* reset the standing time if the alarm is still going. must stand for the entire time */

					if(total_sit_time >= sit_time_limit) { /* turn on the alarm */
						sat_too_long_alarm = true;
					}
				}

				if(sat_too_long_alarm) { /* turn on the buzzer */
					start_alarm(handle);
				}
			} else { /* user is standing */
				total_stand_time += delta; /* stand time can accumulate if the alarm has not gone off (eg: stand for 1.5 minutes, then 0.5 minutes, this is sufficient to reset the sitting timer ) */
				stop_alarm(handle);

				if(total_stand_time >= stand_time_limit) { /* user stood for long enough */
					sat_too_long_alarm = false;
					total_sit_time = total_stand_time = 0;
					play_jingle();
				}
			}
		} else {
			Serial.println("OccupancyTimer needs OccupancyDetector, please call init!");
			alarm_pattern = NULL;
		}
	}
}

void OccupancyTimer::Init(OccupancyDetector *_detector, const BuzzerPattern *_pattern, const BuzzerJingle *_jingle) {
	detector = _detector;
	alarm_pattern = (_pattern) ? _pattern : &ALARM_PATTERN;
	alarm_jingle = (_jingle) ? _jingle : &SIT_OK_JINGLE;
}
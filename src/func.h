#pragma once
#include <Arduino.h>

void save_time(uint32_t& time);

uint32_t read_time();

void save_pwm_max(byte& pwm_max);

byte read_pwm_max();

void checkSerial(uint32_t& global_time, byte& pwm_max);
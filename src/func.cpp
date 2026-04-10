#include <Arduino.h>
#include <string.h>
#include <EEPROM.h>

void save_time(uint32_t& time) {
  EEPROM.put(0, time);
}

uint32_t read_time() {
  uint32_t time;
  EEPROM.get(0, time);
  return time;
}

void save_pwm_max(byte& pwm_max) {
    EEPROM.put(33, pwm_max);
    if (debug) Serial.println(F("brightness saved"));
}

byte read_pwm_max() {
    byte pwm_max;
    EEPROM.get(33, pwm_max);
    if (debug) Serial.println(F("brightness read"));
    return pwm_max;
}


void checkSerial(uint32_t& global_time, byte& pwm_max) {
  uint32_t time;
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n'); // читаем строку до \n
    cmd.trim(); // убрать пробелы

    int eqIndex = cmd.indexOf('=');
    if (eqIndex == -1) return; // нет '='

    String name = cmd.substring(0, eqIndex);
    String valueStr = cmd.substring(eqIndex + 1);

    if (name == "set_time") {
      time = valueStr.toInt(); // преобразование в число
      Serial.print(F("\nThe sunrise time saved and set for "));
      Serial.print(time);
      Serial.println(F(" minutes\n"));
      save_time(time);
      global_time = read_time() * 1000 * 60;
    } 
    else if (name == "set_brightness") {
      pwm_max = byte(constrain(valueStr.toInt(), 0, 255)); // преобразование в число
      save_pwm_max(pwm_max);
      Serial.print(F("\nMax brightness saved and set for "));
      Serial.println(pwm_max);
    }
    else {
      Serial.println(F("Uncnown command\n"));
    }
  }
}


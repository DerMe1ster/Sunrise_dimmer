#include <Arduino.h>
#include <EEPROM.h>

#define PWM_pin 3
#define pwm_min 1
#define pwm_max 255
#define gamma 2.2

#define debug 0

void save(uint32_t& time) {
  EEPROM.put(0, time);
}

uint32_t read() {
  uint32_t time;
  EEPROM.get(0, time);
  return time;
}

void readTime(uint32_t& global_time) {
  if(Serial.available()) {
    uint32_t time;
    time = Serial.parseInt();
    Serial.print(F("\nThe sunrise time saved and set for "));
    Serial.print(time);
    Serial.println(F(" minutes\n"));
    save(time);
    global_time = read() * 1000 * 60;
  }
}


int main() {
  init();
  Serial.begin(9600);
  pinMode(PWM_pin, OUTPUT);
  digitalWrite(PWM_pin, 0);
  TCCR1B = (TCCR1B & 0xF8) | 1;
  TCCR2B = (TCCR2B & 0xF8) | 1;

  uint32_t last;
  uint32_t time = read();
  uint32_t global_time = read() * 1000 * 60;
  byte pwm;

  Serial.print(F("Now sunrise time is set for "));
  Serial.print(time);
  Serial.println(F(" minutes\n"));

  Serial.println(F("Send the number of minutes during which the sunrise shoud last"));

  while(1) {
    if(millis() - last >= 10) {
      last = millis();
      readTime(global_time);

      if(global_time >= millis()) {
        pwm = map(millis(), 0, global_time, pwm_min, pwm_max);
        pwm = int(pow(pwm / 255.0, gamma) * 255.0);
        pwm = constrain(pwm, pwm_min, pwm_max);
        analogWrite(PWM_pin, pwm);

        if(debug) {Serial.print(F("pwm = ")); Serial.print(pwm); Serial.print(F(" | millis = ")); Serial.println(millis());}
      }
      else{
        analogWrite(PWM_pin, pwm_max);
      }
    }
  }
}
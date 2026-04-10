#include <Arduino.h>
#include <EEPROM.h>
#include <func.h>

#define PWM_pin 3
#define pwm_min 1
byte pwm_max;
#define gamma 2.2

int main() {
  init();
  Serial.begin(9600);
  pinMode(PWM_pin, OUTPUT);
  digitalWrite(PWM_pin, 0);
  TCCR1B = (TCCR1B & 0xF8) | 1;
  TCCR2B = (TCCR2B & 0xF8) | 1;

  uint32_t last;
  uint32_t time = read_time();
  uint32_t global_time = read_time() * 1000 * 60;
  byte pwm;

  Serial.print(F("Sunrise time = "));
  Serial.print(time);
  Serial.print(F(" minutes\n"));
  Serial.print(F("Max brightness = "));
  pwm_max = read_pwm_max();
  Serial.print(pwm_max);
  Serial.print(F(" (a number in 1-255 range)\n\n"));

  Serial.println(F("Commands list:"));
  Serial.println(F("set_time={a number of minutes}"));
  Serial.println(F("set_brightness={a number in range 1-255}"));

  while(1) {
    if(millis() - last >= 10) {
      last = millis();
      checkSerial(global_time, pwm_max);

      if(global_time >= millis()) {
        pwm = map(millis(), 0, global_time, pwm_min, pwm_max);
        pwm = int(pow(pwm / 255.0, gamma) * 255.0);
        pwm = constrain(pwm, pwm_min, pwm_max);
        analogWrite(PWM_pin, pwm);

        //if(debug) {Serial.print(F("pwm = ")); Serial.print(pwm); Serial.print(F(" | millis = ")); Serial.println(millis());}
      }
      else{
        analogWrite(PWM_pin, pwm_max);
      }
    }
  }
}
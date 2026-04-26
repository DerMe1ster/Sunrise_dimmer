#include <Arduino.h>
#include <EEPROM.h>

#define PWM_pin 3
uint32_t global_time;

struct Settings {
  uint32_t time;
  byte pwm_max;
  byte pwm_min;
  float gamma;
};

Settings settings;

void save(Settings& settings) {
  EEPROM.put(0, settings);
}

Settings read() {
  Settings settings;
  EEPROM.get(0, settings);
  return settings;
}

void checkSerial() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n'); // читаем строку до \n
    cmd.trim(); // убрать пробелы

    int eqIndex = cmd.indexOf('=');
    if (eqIndex == -1) return; // нет '='

    String name = cmd.substring(0, eqIndex);
    String valueStr = cmd.substring(eqIndex + 1);

    if(name == "set_time") {
      settings.time = valueStr.toInt(); // преобразование в число
      Serial.print(F("\nThe sunrise time saved and set for "));
      Serial.print(settings.time);
      Serial.println(F(" minutes\n"));
      save(settings);
      global_time = read().time * 1000 * 60;
    } 
    else if(name == "set_max_pwm") {
      settings.pwm_max = byte(constrain(valueStr.toInt(), 0, 255)); // преобразование в число
      Serial.print(F("\nMax pwm saved and set for "));
      Serial.println(settings.pwm_max);
      save(settings);
    }
    else if(name == "set_min_pwm") {
      settings.pwm_min = byte(constrain(valueStr.toInt(), 0, 255)); // преобразование в число
      Serial.print(F("\nMin pwm saved and set for "));
      Serial.println(settings.pwm_min);
      save(settings);
    }
    else if(name == "set_gamma") {
      settings.gamma = valueStr.toFloat();
      Serial.print(F("\nGamma saved and set for "));
      Serial.println(settings.gamma);
      save(settings);
    }
    else {
      Serial.println(F("Uncnown command\n"));
    }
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
  global_time = read().time * 1000 * 60;
  settings.pwm_max = read().pwm_max;
  settings.pwm_min = read().pwm_min;
  settings.gamma = read().gamma;
  byte pwm;

  Serial.println(F("Saved parameters:"));

  Serial.print(F("Sunrise time = "));
  Serial.print(read().time);
  Serial.print(F(" minutes\n"));

  Serial.print(F("Max pwm = "));
  Serial.print(settings.pwm_max);
  Serial.print(F(" (a number in 1-255 range)\n"));

  Serial.print(F("Min pwm = "));
  Serial.print(settings.pwm_min);
  Serial.print(F(" (a number in 1-255 range)\n"));

  Serial.print(F("Gamma = "));
  Serial.println(settings.gamma);

  Serial.println(F("\nCommands list:"));
  Serial.println(F("set_time={a number of minutes}"));
  Serial.println(F("set_max_pwm={a number in range 1-255}"));
  Serial.println(F("set_min_pwm={a number in range 1-255}"));
  Serial.println(F("set_gamma={a number with point (as 2.2)}"));

  while(1) {
    if(millis() - last >= 10) {
      last = millis();
      checkSerial();

      if(global_time >= millis()) {
        pwm = map(millis(), 0, global_time, settings.pwm_min, settings.pwm_max);
        pwm = int(pow(pwm / float(settings.pwm_max), settings.gamma) * settings.pwm_max);
        pwm = constrain(pwm, settings.pwm_min, settings.pwm_max);
        analogWrite(PWM_pin, pwm);
      }
      else{
        analogWrite(PWM_pin, settings.pwm_max);
      }
    }
  }
}
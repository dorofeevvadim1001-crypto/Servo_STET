#include <Servo_STET.h>

Servo_STET srv;

uint32_t timer = 0;
int angle = 0;

void setup() {
  srv.attach(3); // Настраиваем пин, к которому подключен сервопривод
}

void loop() {
  // Каждую секунду меняем целевой угол: 0 -> 90 -> 180
  if (millis() - timer >= 1000) {
    timer = millis();
    angle += 90;
    if (angle > 180) angle = 0;
  }

  // ВАЖНО: write() должен крутиться в loop() постоянно без delay(),
  // чтобы библиотека формировала управляющие импульсы
  srv.write(angle);
}

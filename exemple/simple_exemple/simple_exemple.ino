#include <Servo_STET.h>

Servo_STET srv;

unsigned long timer = 0;
int angle = 0;

void setup() {

  srv.attach(3);
  // Настраиваем пин, к которому подключен сервопривод
}

void loop() {
  // Каждую секунду меняем целевой угол: 0 -> 90 -> 180
  //ВАЖНО! Никаких delay() и тд библиотека работает на  счетчиках millis() чтобы не занимать TIMER 1
  if (millis() - timer >= 1000) {
    timer = millis();
    angle += 90;
    if (angle > 180) angle = 0;
  }

  srv.write(angle)  //Записываем угол
  srv.tick();    //Вызывать всегда в loop() именно эта функция генерирует импульсы
}

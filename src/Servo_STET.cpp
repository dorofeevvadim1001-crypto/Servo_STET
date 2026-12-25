#include "Servo_STET.h"

long Servo_STET::map_cust(const long& value, const long& minStart, const long& maxStart, const long& minFin, const long& maxFin) {

	long Fin = ((value - minStart)) * (maxFin - minFin) / (maxStart - minStart) + minFin;
	return Fin;
}

void Servo_STET::attach(int pin) {
	this->pin = pin;
	pinMode(pin, OUTPUT);
	flag_pin = 1;
}

void Servo_STET::write(int angle) {

	this->angle = constrain(angle, 0, 180);

	if (!flag_pin) {
		Serial.println("'Servo_STET': please pointers a pin");
	}
	else {


		flag_smooth = false;

		if (this->angle != last_angle) {
			target_dura = map_cust(this->angle, 0, 180, 544, 2400);
			last_angle = this->angle;
		}


	}
}

void Servo_STET::write(int angle, int speed) {


	this->angle = constrain(angle, 0, 180);
	speed = constrain(speed, 0, 200);


	if (!flag_pin) {
		Serial.println("'Servo_STET': please pointers a pin");
	}
	else if (speed <= 0) {
		return;
	}
	else {

		if (this->angle != last_angle) {
			target_dura = map_cust(this->angle, 0, 180, 544, 2400);
			last_angle = this->angle;
		}

		freq = 1000 / speed;

		flag_smooth = true;

	}
}


void Servo_STET::tick() {
	if (!flag_pin) return;
	else {
		if (flag_smooth) {


			if (millis() - timer >= freq && dura != target_dura) {

				if (target_dura < dura) {

					dura = constrain(dura -= 10, target_dura, 2400);
				}

				if (target_dura > dura) {

					dura = constrain(dura += 10, 544, target_dura);
				}

				timer = millis();
			}

		}
		else {
			dura = target_dura;
		}

		if (millis() - timer_mill > 20) {
			timer_mill = millis();
			timer_mic = micros();
			digitalWrite(pin, HIGH);
			flag_state = true;

		}


		if (flag_state && micros() - timer_mic > dura) {

			flag_state = false;
			digitalWrite(pin, LOW);

		}


	}
}

int Servo_STET::read(){
	int res = 0;
	return res = ((dura - 544)) * (180 - 0) / (2400 - 544) + 544;
}

bool Servo_STET::isReady(){
	if (dura == target_dura) {
		return true;
	}
	else {
		return false;
	}

}

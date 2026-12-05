// 
// 
// 

#include "Servo_STET.h"

long Servo_STET::map_cust(const long& value, const long& minStart, const long& maxStart, const long& minFin, const long& maxFin){

	long Fin = ((value - minStart)) * (maxFin - minFin) / (maxStart - minStart) + minFin;
	return Fin;
}

void Servo_STET::attach(int pin) {
	this->pin = pin;
	pinMode(pin, OUTPUT);
	flag_pin = 1;
}

void Servo_STET::write(int angle) {
	if (!flag_pin) {
		Serial.println("'Servo_STET': please pointers a pin");
	}
	else {

		if(angle != last_angle){
		    dura = map_cust(angle, 0, 180, 544, 2400);
			last_angle = angle;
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


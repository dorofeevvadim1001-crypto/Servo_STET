// Serv1o_STET.h

#ifndef _Servo_STET_h
#define _Servo_STET_h

#if defined(ARDUINO) && ARDUINO >= 100
#include "arduino.h"
#else
#include "WProgram.h"
#endif

class Servo_STET {
private:
	int angle = 0;
	int last_angle = -1;
	int pin = 0;
	int freq = 0;
	bool flag_state = false;
	bool flag_pin = false;
	bool flag_smooth = false;
	unsigned long target_dura = 544;
	unsigned long dura = 544;
	unsigned long timer = 0;
	unsigned long timer_mic = 0;
	unsigned long timer_mill = 0;

	long map_cust(const long& value, const long& minStart, const long& maxStart, const long& minFin, const long& maxFin);

public:
	void attach(int pin);
	void write(int angle);
	void write(int angle, int speed);
    int read();
    void isReady();
	void tick();
};


#endif


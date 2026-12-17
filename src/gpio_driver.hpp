#include "pico/stdlib.h"
#include <pico/time.h>

[[noreturn]] void stop_all_operations();

void nop_sleep_64ns() {
	__asm volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop");
}

class OutputPin {
	uint pin_;
	bool state;
public:
	explicit OutputPin(uint pin) : pin_(pin) {
		gpio_init(pin_);
		gpio_set_dir(pin_, GPIO_OUT);
		gpio_put(pin_, 0);
		state = 0;
	}
	void write(bool high) {
		gpio_put(pin_, high);
		state = high;
	}
	bool get_state() const {
		return state;
	}
};

class InputPin {
	uint pin_;
	public:
	explicit InputPin(uint pin, bool pull_down = true) : pin_(pin) {
		gpio_init(pin_);
		gpio_set_dir(pin_, GPIO_IN);
		if (pull_down) gpio_pull_down(pin_);
	}
	bool read() const {
		return gpio_get(pin_);
	}
};

OutputPin led{25};
void stop_all_operations() {
	while(true) {
		led.write(1);
		sleep_ms(300);
		led.write(0);
		sleep_ms(300);
	}
}


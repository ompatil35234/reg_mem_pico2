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

class BidirectionalPin {
public:
	enum gpio_type { input_pin, output_pin };
private:
	uint pin_;
	gpio_type type_;
	bool state_;
public:
	explicit BidirectionalPin(uint pin) : pin_(pin) {
		gpio_init(pin_);
		gpio_set_dir(pin_, GPIO_IN);
		type_ = input_pin;
		state_ = 0;
	}
	void write(const bool high) {
		if(type_ == output_pin) {
			gpio_put(pin_, high);
			state_ = high;
		} else {
			stop_all_operations();
		}
	}
	bool get_state() const {
		if(type_ == output_pin) {
			return state_;
		} else {
			stop_all_operations();
		}
	}
	bool read() const {
		if(type_ == input_pin) {
			return gpio_get(pin_);
		} else {
			stop_all_operations();
		}
	}
	void set_type(const gpio_type type) {
		if(type_ != type) {
			if(type == output_pin) {
				gpio_put(pin_, state_);
				gpio_set_dir(pin_, GPIO_OUT);
			} else {
				gpio_set_dir(pin_, GPIO_IN);
			}
		}
		type_ = type;
	}
	gpio_type get_type() const {
		return type_;
	}
};

void stop_all_operations() {
	OutputPin led{25};
	while(true) {
		led.write(1);
		sleep_ms(300);
		led.write(0);
		sleep_ms(300);
	}
}


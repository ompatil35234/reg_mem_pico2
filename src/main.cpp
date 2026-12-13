#include "gpio_driver.hpp"
#include <pico/time.h>



constexpr uint8_t BRH_JMP = 0x00;
constexpr uint8_t BRH_JNVR = 0x01;
constexpr uint8_t BRH_JZ = 0x02;
constexpr uint8_t BRH_JNZ = 0x03;
constexpr uint8_t BRH_JO = 0x04;
constexpr uint8_t BRH_JNO = 0x05;
constexpr uint8_t BRH_JS = 0x06;
constexpr uint8_t BRH_JNS = 0x07;
constexpr uint8_t BRH_JB = 0x08;
constexpr uint8_t BRH_JNB = 0x09;
constexpr uint8_t BRH_JA = 0x0a;
constexpr uint8_t BRH_JNA = 0x0b;
constexpr uint8_t BRH_JL = 0x0c;
constexpr uint8_t BRH_JNL = 0x0d;
constexpr uint8_t BRH_JGE = 0x0e;
constexpr uint8_t BRH_JNGE = 0x0f;


constexpr uint16_t PORT_SCREEN_Y = 0xFF00;
constexpr uint16_t PORT_SCREEN = 0xFF01;
constexpr uint16_t PORT_BUTTONS = 0xFF02;
constexpr uint16_t PORT_TIMER_RESET = 0xFF03;
constexpr uint16_t PORT_TIMER_S = 0xFF04;
constexpr uint16_t PORT_TIMER_S_256 = 0xFF05;
constexpr uint16_t PORT_TIMER_S_65536 = 0xFF06;

constexpr uint settle_us = 10;
constexpr uint on_time_us = 200;
constexpr uint off_time_us = 100;


enum Register : uint8_t {
	R0 = 0, R1, R2, R3, R4, R5, R6, R7,
	R8, R9, R10, R11, R12, R13, R14, R15
};

constexpr uint8_t GPIO_WRITE_LATCH = 17;
constexpr uint8_t GPIO_READ_LATCH = 16;

constexpr uint8_t GPIO_READ_PIN = 15; // QH
constexpr uint8_t GPIO_READ_CLOCK = 14; // SH/!LD
constexpr uint8_t GPIO_READ_SERIAL_CLOCK = 13; // CLK

constexpr uint8_t GPIO_MOV_REG_SIG = 7;
constexpr uint8_t GPIO_WRITE_REG_SIG = 6;
constexpr uint8_t GPIO_READ_RAM_SIG = 5;
constexpr uint8_t GPIO_WRITE_RAM_SIG = 4;
constexpr uint8_t GPIO_ALU_OP_SIG = 3;
constexpr uint8_t GPIO_OP_SIG = 2;



InputPin read_pin{GPIO_READ_PIN};
OutputPin read_clock{GPIO_READ_CLOCK};
OutputPin read_serial_clock{GPIO_READ_SERIAL_CLOCK};


uint16_t bus_read_short() {
	uint16_t ret = 0;
	read_clock.write(0);
	nop_sleep_64ns();
	read_clock.write(1);
	for(int i = 0; i < 16; i++) {
		nop_sleep_64ns();
		bool bit = read_pin.read();
		ret = ret | ((uint16_t)bit << i);
		read_serial_clock.write(1);
		nop_sleep_64ns();
		read_serial_clock.write(0);
	}
	return ret;
}



// OutputPin write_reg_sig{GPIO_WRITE_REG_SIG};
// OutputPin write_ram_sig{GPIO_WRITE_RAM_SIG};
// OutputPin read_ram_sig{GPIO_READ_RAM_SIG};
// OutputPin alu_op_sig{GPIO_ALU_OP_SIG};
// OutputPin op_sig{GPIO_OP_SIG};


void write_reg(Register reg, uint8_t val) {
}

void write_ram(Register reg, uint16_t addr) {
}

void read_ram(uint16_t addr, Register reg) {
}

uint8_t alu_op(Register regA, Register regB, Register regC, uint8_t op_type, uint8_t op_mask) {
	return 0;
}






int main() {
	stdio_init_all();

	sleep_ms(1000);

	OutputPin led{25};

	uint16_t val = bus_read_short();

	for(int i = 0; i < 16; i++) {
		bool b = val & 0x8000;
		val <<= 1;
		led.write(1);
		sleep_ms(200 + 800 * b);
		led.write(0);
		sleep_ms(400);
	}

	while(true) {
		sleep_ms(10);
	}
}




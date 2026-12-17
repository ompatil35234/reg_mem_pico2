#include "gpio_driver.hpp"
#include <hardware/timer.h>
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
constexpr uint16_t PORT_TIMER_S_256 = 0xFF05;
constexpr uint16_t PORT_TIMER_S_65536 = 0xFF06;

constexpr uint settle_us = 10;
constexpr uint on_time_us = 200;
constexpr uint off_time_us = 100;



void max7219_send_raw(uint8_t reg, uint8_t data, OutputPin &din, OutputPin &cs, OutputPin &clk) {
    uint16_t packet = ((uint16_t)reg << 8) | data;

    cs.write(0);
    nop_sleep_64ns();

    for (int i = 15; i >= 0; i--) {
        clk.write(0);
        din.write((packet & (1u << i)));
        nop_sleep_64ns();
        clk.write(1);
        nop_sleep_64ns();
    }

    din.write(0);
    clk.write(0);
    cs.write(1);
    nop_sleep_64ns();
}

void max7219_init(OutputPin &din, OutputPin &cs, OutputPin &clk) {
    din.write(0);
    cs.write(0);
    clk.write(0);
    max7219_send_raw(0x0C, 0x00, din, cs, clk); // Shutdown
    max7219_send_raw(0x0F, 0x00, din, cs, clk); // Display Test Off
    max7219_send_raw(0x09, 0x00, din, cs, clk); // No decode
    max7219_send_raw(0x0B, 0x07, din, cs, clk); // Scan 8 digits
    max7219_send_raw(0x0A, 0x05, din, cs, clk); // Intensity

    for (uint8_t row = 1; row <= 8; row++) {
        max7219_send_raw(row, 0x00, din, cs, clk);
    }
    max7219_send_raw(0x0C, 0x01, din, cs, clk); // Normal Operation
}

void max7219_set_row(uint8_t y, uint8_t state, OutputPin &din, OutputPin &cs, OutputPin &clk) {
    if (y > 7) { return; }

    max7219_send_raw(y + 1, state, din, cs, clk);
}

enum Register : uint8_t {
	R0 = 0, R1, R2, R3, R4, R5, R6, R7,
	R8, R9, R10, R11, R12, R13, R14, R15
};


constexpr uint8_t GPIO_READ_PIN = 15; // QH
constexpr uint8_t GPIO_READ_CLOCK = 14; // SH/!LD
constexpr uint8_t GPIO_READ_SERIAL_CLOCK = 13; // CLK

constexpr uint8_t GPIO_ALU_WRITE_PIN = 9;
constexpr uint8_t GPIO_ALU_WRITE_CLOCK = 10;
constexpr uint8_t GPIO_ALU_WRITE_SERIAL_CLOCK = 11;

constexpr uint8_t GPIO_OP_SIG = 4;
constexpr uint8_t GPIO_WRITE_REG_SIG = 21;
constexpr uint8_t GPIO_READ_REG_SIG = 20;
constexpr uint8_t GPIO_WRITE_RAM_SIG = 19;
constexpr uint8_t GPIO_READ_RAM_SIG = 18;

constexpr uint8_t GPIO_BUTTON_0 = 5;
constexpr uint8_t GPIO_BUTTON_1 = 6;
constexpr uint8_t GPIO_BUTTON_2 = 7;
constexpr uint8_t GPIO_BUTTON_3 = 8;

constexpr uint8_t GPIO_TIMER_RESET = 2;
constexpr uint8_t GPIO_TIMER_PIN = 3;
constexpr uint8_t GPIO_TIMER_CLOCK = 17;
constexpr uint8_t GPIO_TIMER_SERIAL_CLOCK = 16;

constexpr uint8_t GPIO_MAX7219_DIN = 27;
constexpr uint8_t GPIO_MAX7219_CS = 26;
constexpr uint8_t GPIO_MAX7219_CLK = 22;

constexpr uint8_t GPIO_MASTER_NOTIFY = 12;


InputPin read_pin{GPIO_READ_PIN};
OutputPin read_clock{GPIO_READ_CLOCK};
OutputPin read_serial_clock{GPIO_READ_SERIAL_CLOCK};

OutputPin alu_write_pin{GPIO_ALU_WRITE_PIN};
OutputPin alu_write_clock{GPIO_ALU_WRITE_CLOCK};
OutputPin alu_write_serial_clock{GPIO_ALU_WRITE_SERIAL_CLOCK};

InputPin op_sig{GPIO_OP_SIG};
InputPin write_reg_sig{GPIO_WRITE_REG_SIG};
InputPin read_reg_sig{GPIO_READ_REG_SIG};
InputPin write_ram_sig{GPIO_WRITE_RAM_SIG};
InputPin read_ram_sig{GPIO_READ_RAM_SIG};

OutputPin timer_reset{GPIO_TIMER_RESET};
InputPin timer_pin{GPIO_TIMER_PIN};
OutputPin timer_clock{GPIO_TIMER_CLOCK};
OutputPin timer_serial_clock{GPIO_TIMER_SERIAL_CLOCK};

InputPin button_0{GPIO_BUTTON_0};
InputPin button_1{GPIO_BUTTON_1};
InputPin button_2{GPIO_BUTTON_2};
InputPin button_3{GPIO_BUTTON_3};

OutputPin max7219_din{GPIO_MAX7219_DIN};
OutputPin max7219_cs{GPIO_MAX7219_CS};
OutputPin max7219_clk{GPIO_MAX7219_CLK};

OutputPin master_notify{GPIO_MASTER_NOTIFY};



uint16_t bus_read_short() {
	uint16_t ret = 0;
	read_clock.write(0);
	nop_sleep_64ns();
	read_clock.write(1);
	for (int i = 0; i < 16; i++) {
		nop_sleep_64ns();
		bool bit = read_pin.read();
		ret = ret | ((uint16_t)bit << i);
		read_serial_clock.write(1);
		nop_sleep_64ns();
		read_serial_clock.write(0);
	}
	return ret;
}

uint16_t read_timer() {
	uint16_t ret = 0;
	timer_clock.write(0);
	nop_sleep_64ns();
	timer_clock.write(1);
	for (int i = 0; i < 16; i++) {
		nop_sleep_64ns();
		bool bit = timer_pin.read();
		ret = ret | ((uint16_t)bit << i);
		timer_serial_clock.write(1);
		nop_sleep_64ns();
		timer_serial_clock.write(0);
	}
	return ret;
}

void alu_bus_write_short(uint16_t val) {
	for (int i = 0; i < 16; i++) {
		alu_write_pin.write(val & 1);
		nop_sleep_64ns();
		alu_write_serial_clock.write(1);
		nop_sleep_64ns();
		alu_write_serial_clock.write(0);

		val >>= 1;
	}
	nop_sleep_64ns();
	alu_write_clock.write(1);
	nop_sleep_64ns();
	alu_write_clock.write(0);
	alu_write_pin.write(0);
}

uint8_t registers[16] = { 0, 0, 0, 0, 0, 0, 0, 0,
						  0, 0, 0, 0, 0, 0, 0, 0 };
__asm__(R"(
    .section .data.ruca_ram,"aw",%progbits
    .balign 4
    .global ruca_ram
    .type ruca_ram, %object
ruca_ram:
    .incbin "rams/empty.ram"
    .fill 65536 - (. - ruca_ram), 1, 0
    .size ruca_ram, 65536
)");

extern uint8_t ruca_ram[65536];

uint8_t screen_state[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
uint8_t screen_y = 0;

uint8_t get_reg_helper(uint8_t reg) {
	if (reg & 0xF0) {
		stop_all_operations();
	} else if (reg == 0) {
		return 0;
	} else {
		return registers[reg];
	}
}

void set_reg_helper(uint8_t reg, uint8_t val) {
	if (reg & 0xF0) {
		stop_all_operations();
	} else if (reg == 0) {
	} else {
		registers[reg] = val;
	}
}


void write_reg() {
	uint16_t input = bus_read_short();
	uint8_t reg = input >> 12;
	uint8_t val = input & 0xFF;
	set_reg_helper(reg, val);
}

void read_reg() {
	uint16_t regs = bus_read_short();
	uint8_t regA = regs >> 12;
	uint8_t regB = (regs >> 8) & 0x0F;
	uint8_t regA_val = get_reg_helper(regA);
	uint8_t regB_val = get_reg_helper(regB);
	alu_bus_write_short((regA_val << 8) | regB_val);
}

void write_ram() {
	uint16_t input = bus_read_short();
	uint8_t reg = input >> 12;
	uint8_t reg_hi = (input >> 4) & 0x0F;
	uint8_t reg_lo = input & 0x0F;
	uint8_t val = get_reg_helper(reg);
	uint16_t dst = (get_reg_helper(reg_hi) << 8) | get_reg_helper(reg_lo);
	if ((dst & 0xFF00) == 0xFF00) { // mmio
		if (dst == PORT_SCREEN) {
			screen_state[screen_y] = val;
			max7219_set_row(screen_y, val, max7219_din, max7219_cs, max7219_clk);
			screen_y = (screen_y + 1) & 0x07;
		} else if (dst == PORT_SCREEN_Y) {
			if (val >= 8) {
				stop_all_operations();
			} else {
				screen_y = val;
			}
		} else if (dst == PORT_TIMER_RESET) {
			timer_reset.write(1);
			nop_sleep_64ns();
			timer_reset.write(0);
		} else {
			stop_all_operations();
		}
		return;
	}
	ruca_ram[dst] = val;
}

void read_ram() {
	uint16_t input = bus_read_short();
	uint8_t reg = input >> 12;
	uint8_t reg_hi = (input >> 4) & 0x0F;
	uint8_t reg_lo = input & 0x0F;
	uint16_t src = (get_reg_helper(reg_hi) << 8) | get_reg_helper(reg_lo);
	if ((src & 0xFF00) == 0xFF00) { // mmio
		if (src == PORT_SCREEN) {
			set_reg_helper(reg, screen_state[screen_y]);
		} else if (src == PORT_SCREEN_Y) {
			set_reg_helper(reg, screen_y);
		} else if (src == PORT_BUTTONS) {
			set_reg_helper(reg, (button_0.read() << 3) | (button_1.read() << 2) |
					(button_2.read() << 1) | (uint8_t)button_3.read());
		} else if (src == PORT_TIMER_S_256 || src == PORT_TIMER_S_65536) {
			uint16_t time = read_timer();
			if (src == PORT_TIMER_S_256) {
				set_reg_helper(reg, (uint8_t)(time >> 8));
			} else {
				set_reg_helper(reg, (uint8_t)time);
			}
		} else {
			stop_all_operations();
		}
		return;
	}
	set_reg_helper(reg, ruca_ram[src]);
}

void wait_off(InputPin &in) {
	while (in.read()) {
		nop_sleep_64ns();
	}
}






int main() {
	stdio_init_all();

	sleep_ms(100);

	max7219_init(max7219_din, max7219_cs, max7219_clk);

	master_notify.write(1);

	while (true) {
		while (!op_sig.read()) {
			nop_sleep_64ns();
		}
		if (write_reg_sig.read()) {
			write_reg();
			wait_off(op_sig);
		} else if (read_reg_sig.read()) {
			read_reg();
			wait_off(op_sig);
		} else if (write_ram_sig.read()) {
			write_ram();
			wait_off(op_sig);
		} else if (read_ram_sig.read()) {
			read_ram();
			wait_off(op_sig);
		} else {
			stop_all_operations();
		}
	}

	while (true) {
		sleep_ms(10);
	}
}











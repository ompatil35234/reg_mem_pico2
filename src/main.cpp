#include "gpio_driver.hpp"
#include <pico/time.h>


constexpr uint8_t GPIO_BIT0 = 15;
constexpr uint8_t GPIO_BIT1 = 14;
constexpr uint8_t GPIO_BIT2 = 13;
constexpr uint8_t GPIO_BIT3 = 12;
constexpr uint8_t GPIO_BIT4 = 11;
constexpr uint8_t GPIO_BIT5 = 10;
constexpr uint8_t GPIO_BIT6 = 9;
constexpr uint8_t GPIO_BIT7 = 8;

constexpr uint8_t GPIO_WRITE_LATCH = 17;
constexpr uint8_t GPIO_READ_LATCH = 16;


constexpr uint8_t GPIO_MOV_REG_SIG = 7;
constexpr uint8_t GPIO_WRITE_REG_SIG = 6;
constexpr uint8_t GPIO_READ_RAM_SIG = 5;
constexpr uint8_t GPIO_WRITE_RAM_SIG = 4;
constexpr uint8_t GPIO_ALU_OP_SIG = 3;
constexpr uint8_t GPIO_OP_SIG = 2;


constexpr uint8_t ADD_ALU_ID = 0;
// !A | !B | ~carry | 0 or carry
constexpr uint8_t BIN_OP_ADD_MASK = 0b0000;
constexpr uint8_t BIN_OP_ADC_MASK = 0b0010;
constexpr uint8_t BIN_OP_SUB_MASK = 0b0101;
constexpr uint8_t BIN_OP_SBB_MASK = 0b0111;
constexpr uint8_t UN_OP_NEG_MASK =  0b1001; // A = %rX, B = %r0
constexpr uint8_t UN_OP_INC_MASK =  0b0001; // A = %rX, B = %r0
constexpr uint8_t UN_OP_DEC_MASK =  0b0100; // A = %rX, B = %r0

constexpr uint8_t LOG_ALU_ID = 1;
// !A | !B | op (and=0 xor=1) | !out
constexpr uint8_t BIN_OP_AND_MASK =   0b0000;
constexpr uint8_t BIN_OP_NAND_MASK =  0b0001;
constexpr uint8_t BIN_OP_OR_MASK =    0b1101;
constexpr uint8_t BIN_OP_NOR_MASK =   0b1100;
constexpr uint8_t BIN_OP_IMP_MASK =   0b0101;
constexpr uint8_t BIN_OP_NIMP_MASK =  0b0100;
constexpr uint8_t BIN_OP_RIMP_MASK =  0b1001;
constexpr uint8_t BIN_OP_RNIMP_MASK = 0b1000;
constexpr uint8_t BIN_OP_XOR_MASK =   0b0010;
constexpr uint8_t BIN_OP_XNOR_MASK =  0b0011;
constexpr uint8_t UN_OP_NOT_MASK =    0b0101; // A = %rX, B = %r0
constexpr uint8_t UN_OP_MOV_MASK =    0b0100; // A = %rX, B = %r0

constexpr uint8_t BIT_ALU_ID = 2;
// 0 | dir (l=0 r=1) | ins | roll
constexpr uint8_t UN_OP_SHL_MASK = 0b0000;
constexpr uint8_t UN_OP_SHR_MASK = 0b0100;
constexpr uint8_t UN_OP_SAR_MASK = 0b0110;
constexpr uint8_t UN_OP_ROL_MASK = 0b0001;
constexpr uint8_t UN_OP_ROR_MASK = 0b0101;

constexpr uint8_t INS_ALU_ID = 3;
// !A | swap | op (clz=0 pcnt=1) | 0
constexpr uint8_t UN_OP_CLZ_MASK =  0b0000;
constexpr uint8_t UN_OP_CTZ_MASK =  0b0100;
constexpr uint8_t UN_OP_CLO_MASK =  0b1000;
constexpr uint8_t UN_OP_CTO_MASK =  0b1100;
constexpr uint8_t UN_OP_PCNT_MASK = 0b0010;
constexpr uint8_t UN_OP_ZCNT_MASK = 0b1010;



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

constexpr uint settle_us = 10;
constexpr uint on_time_us = 200;
constexpr uint off_time_us = 100;




class BidirectionalBus8 {
private:
	BidirectionalBus8();
public:
	static BidirectionalPin bit0; // MSB
	static BidirectionalPin bit1;
	static BidirectionalPin bit2;
	static BidirectionalPin bit3;
	static BidirectionalPin bit4;
	static BidirectionalPin bit5;
	static BidirectionalPin bit6;
	static BidirectionalPin bit7;
	
	static OutputPin write_latch;
	static InputPin read_latch;

	static void set_all_input() {
		bit0.set_type(BidirectionalPin::input_pin);
		bit1.set_type(BidirectionalPin::input_pin);
		bit2.set_type(BidirectionalPin::input_pin);
		bit3.set_type(BidirectionalPin::input_pin);
		bit4.set_type(BidirectionalPin::input_pin);
		bit5.set_type(BidirectionalPin::input_pin);
		bit6.set_type(BidirectionalPin::input_pin);
		bit7.set_type(BidirectionalPin::input_pin);
	}

	static void set_all_output() {
		bit0.set_type(BidirectionalPin::output_pin);
		bit1.set_type(BidirectionalPin::output_pin);
		bit2.set_type(BidirectionalPin::output_pin);
		bit3.set_type(BidirectionalPin::output_pin);
		bit4.set_type(BidirectionalPin::output_pin);
		bit5.set_type(BidirectionalPin::output_pin);
		bit6.set_type(BidirectionalPin::output_pin);
		bit7.set_type(BidirectionalPin::output_pin);
	}

	static bool write_byte(uint8_t byte) {
		if(read_latch.read()) {
			stop_all_operations();
			return false;
		}
		set_all_output();
		bit0.write(byte & 0x80);
		bit1.write(byte & 0x40);
		bit2.write(byte & 0x20);
		bit3.write(byte & 0x10);
		bit4.write(byte & 0x08);
		bit5.write(byte & 0x04);
		bit6.write(byte & 0x02);
		bit7.write(byte & 0x01);
		sleep_us(settle_us);
		write_latch.write(1);
		if(read_latch.read()) {
			set_all_input();
			stop_all_operations();
			return false;
		}
		sleep_us(on_time_us);
		write_latch.write(0);
		set_all_input();
		sleep_us(off_time_us);

		return true;
	}

	static bool read_byte(uint8_t &byte, bool wait_falling = true) {
		// default state is all input
		if(read_latch.read()) {
			stop_all_operations();
			return false;
		}
		while(!read_latch.read()) {
			nop_sleep_64ns();
		}
		byte = 0;
		byte |= bit0.read() << 7;
		byte |= bit1.read() << 6;
		byte |= bit2.read() << 5;
		byte |= bit3.read() << 4;
		byte |= bit4.read() << 3;
		byte |= bit5.read() << 2;
		byte |= bit6.read() << 1;
		byte |= bit7.read() << 0;
		if(wait_falling) {
			while(read_latch.read()) {
				nop_sleep_64ns();
			}
		}

		return true;
	}
};

BidirectionalPin BidirectionalBus8::bit0{GPIO_BIT0};
BidirectionalPin BidirectionalBus8::bit1{GPIO_BIT1};
BidirectionalPin BidirectionalBus8::bit2{GPIO_BIT2};
BidirectionalPin BidirectionalBus8::bit3{GPIO_BIT3};
BidirectionalPin BidirectionalBus8::bit4{GPIO_BIT4};
BidirectionalPin BidirectionalBus8::bit5{GPIO_BIT5};
BidirectionalPin BidirectionalBus8::bit6{GPIO_BIT6};
BidirectionalPin BidirectionalBus8::bit7{GPIO_BIT7};

OutputPin BidirectionalBus8::write_latch{GPIO_WRITE_LATCH};
InputPin BidirectionalBus8::read_latch{GPIO_READ_LATCH};


OutputPin write_reg_sig{GPIO_WRITE_REG_SIG};
OutputPin write_ram_sig{GPIO_WRITE_RAM_SIG};
OutputPin read_ram_sig{GPIO_READ_RAM_SIG};
OutputPin alu_op_sig{GPIO_ALU_OP_SIG};
OutputPin op_sig{GPIO_OP_SIG};


void write_reg(uint8_t reg, uint8_t val) {
	if(reg & 0xF0) {
		stop_all_operations();
	}
	write_reg_sig.write(1);
	op_sig.write(1);
	sleep_us(settle_us);
	BidirectionalBus8::write_byte(reg);
	BidirectionalBus8::write_byte(val);
	write_reg_sig.write(0);
	op_sig.write(0);
	sleep_us(off_time_us);
}

void write_ram(uint8_t reg, uint16_t addr) {
	if(reg & 0xF0) {
		stop_all_operations();
	}
	write_ram_sig.write(1);
	op_sig.write(1);
	sleep_us(settle_us);
	BidirectionalBus8::write_byte(addr >> 8);
	BidirectionalBus8::write_byte(addr & 0xFF);
	BidirectionalBus8::write_byte(reg);
	write_ram_sig.write(0);
	op_sig.write(0);
	sleep_us(off_time_us);
}

void read_ram(uint16_t addr, uint8_t reg) {
	if(reg & 0xF0) {
		stop_all_operations();
	}
	read_ram_sig.write(1);
	op_sig.write(1);
	sleep_us(settle_us);
	BidirectionalBus8::write_byte(addr >> 8);
	BidirectionalBus8::write_byte(addr & 0xFF);
	BidirectionalBus8::write_byte(reg);
	read_ram_sig.write(0);
	op_sig.write(0);
	sleep_us(off_time_us);
}

uint8_t alu_op(uint8_t regA, uint8_t regB, uint8_t regC, uint8_t op_type, uint8_t op_mask) {
	if((regA & 0xF0) || (regB & 0xF0) || (regC & 0xF0)) {
		stop_all_operations();
	}
	alu_op_sig.write(1);
	op_sig.write(1);
	sleep_us(settle_us);
	BidirectionalBus8::write_byte((regA << 4) | regB);
	BidirectionalBus8::write_byte((regC << 4) | op_type);
	BidirectionalBus8::write_byte(op_mask);
	alu_op_sig.write(0);
	op_sig.write(0);

	uint8_t byte;
	BidirectionalBus8::read_byte(byte); // flags
	sleep_us(off_time_us);
	return byte;
}






int main() {
	stdio_init_all();

	BidirectionalBus8::write_latch.write(1);
	while(!BidirectionalBus8::read_latch.read()) {
		sleep_us(100);
	}
	BidirectionalBus8::write_latch.write(0);
	sleep_us(off_time_us);

	uint8_t tmp;

	static const uint8_t hex_digits[16][8] = {
		{ 0x3C, 0x24, 0x24, 0x24, 0x24, 0x24, 0x3C, 0x00 },  // 0
		{ 0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00 },  // 1
		{ 0x3C, 0x04, 0x04, 0x3C, 0x20, 0x20, 0x3C, 0x00 },  // 2
		{ 0x3C, 0x04, 0x04, 0x3C, 0x04, 0x04, 0x3C, 0x00 },  // 3
		{ 0x24, 0x24, 0x24, 0x3C, 0x04, 0x04, 0x04, 0x00 },  // 4
		{ 0x3C, 0x20, 0x20, 0x3C, 0x04, 0x04, 0x3C, 0x00 },  // 5
		{ 0x3C, 0x20, 0x20, 0x3C, 0x24, 0x24, 0x3C, 0x00 },  // 6
		{ 0x3C, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x00 },  // 7
		{ 0x3C, 0x24, 0x24, 0x3C, 0x24, 0x24, 0x3C, 0x00 },  // 8
		{ 0x3C, 0x24, 0x24, 0x3C, 0x04, 0x04, 0x3C, 0x00 },  // 9
		{ 0x3C, 0x24, 0x24, 0x3C, 0x24, 0x24, 0x24, 0x00 },  // A
		{ 0x20, 0x20, 0x20, 0x3C, 0x24, 0x24, 0x3C, 0x00 },  // b
		{ 0x3C, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3C, 0x00 },  // C
		{ 0x04, 0x04, 0x04, 0x3C, 0x24, 0x24, 0x3C, 0x00 },  // d
		{ 0x3C, 0x20, 0x20, 0x3C, 0x20, 0x20, 0x3C, 0x00 },  // E
		{ 0x3C, 0x20, 0x20, 0x3C, 0x20, 0x20, 0x20, 0x00 },  // F
	};
	{
		int button_val = -1;
		while (true) {
			read_ram(PORT_BUTTONS, 1);
			int x;
			for(x = 0; x < 16; x++) {
				write_reg(2, x);
				uint8_t cmpx_flags = alu_op(1, 2, 0, ADD_ALU_ID, BIN_OP_SUB_MASK); // COSZ
				if(cmpx_flags & 0b0001) {
					break;
				}
			}
			if(button_val != x) {
				button_val = x;
				for(int i = 0; i < 8; i++) {
					write_reg(8 + i, hex_digits[button_val][i]);
				}
			}

			for (int i = 0; i < 8; i++) {
				write_ram(8 + i, PORT_SCREEN);
			}
		}
	}


	// while(!true) {
	// 	for(int offset = 0; offset < 4*8; offset += 8) {
	// 		for(int i = 0; i < 8; i++) {
	// 			tmp = read_ram(i + offset);
	// 			write_ram(0xFF01, tmp);
	// 		}
	// 		sleep_ms(100);
	// 	}
	// }


	// while(true) {
	// 	tmp = read_ram(PORT_BUTTONS);
	// 	write_reg(1, tmp);
	// 	regs = read_reg(0, 1);
	// 	for(int i = 0; i < 8; i++) {
	// 		write_ram(PORT_SCREEN, regs.B);
	// 	}
	// 	sleep_ms(1);
	// }

	while(true) {
		sleep_ms(10);
	}
}




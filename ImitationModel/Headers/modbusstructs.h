#ifndef MODBUSSTRUCTS_H
#define MODBUSSTRUCTS_H

#include <cstdint>

typedef union
{
	struct
	{
		uint8_t emergStopFromPCC	:1;
		uint8_t in1					:1;
		uint8_t in2					:1;
		uint8_t in3					:1;
		uint8_t in4					:1;
		uint8_t in5					:1;
		uint8_t reseve1				:1;
		uint8_t reserve2			:1;
	}fld;

	uint8_t data;
}icpconInputs;

typedef union
{
	struct
	{
		uint8_t siren		:1;
		uint8_t out1		:1;
		uint8_t out2		:1;
		uint8_t out3		:1;
		uint8_t out4		:1;
		uint8_t out5		:1;
		uint8_t reserve1	:1;
		uint8_t reserve2	:1;
	}fld;

	uint8_t data;
}icpconOutputs;

#endif // MODBUSSTRUCTS_H

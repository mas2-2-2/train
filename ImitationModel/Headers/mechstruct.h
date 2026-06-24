#ifndef MECHSTRUCT_H
#define MECHSTRUCT_H

#include <cstdint>
#include <QList>
#include "../imitmodelstructdef.h"

struct mechConstants
{
	struct
	{
            double acceleration;
            double accelerationCoefficient;
            double spdToFreqCoefficient;
            double encACoeffB;
            double encACoeffC;
            double encBCoeffB;
            double encBCoeffC;
			double encAPos;
			double encBPos;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
	} bridgeConstants;

	struct
	{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
	} trolleyConstants;

	struct
	{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double gaugeSensACoeffB;
			double gaugeSensACoeffC;
			double gaugeSensBCoeffB;
			double gaugeSensBCoeffC;
			double gaugeSensAWeight;
			double gaugeSensBWeight;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
	} FAGConstants;

		struct
		{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double gaugeSensACoeffB;
			double gaugeSensACoeffC;
			double gaugeSensBCoeffB;
			double gaugeSensBCoeffC;
			double gaugeSensAWeight;
			double gaugeSensBWeight;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
		} ARGConstants;

		struct
		{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
		} MMRotConstants;

		struct
		{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
		} TVMConstants;

		struct
		{
			double acceleration;
			double accelerationCoefficient;
			double spdToFreqCoefficient;
			double encACoeffB;
			double encACoeffC;
			double encBCoeffB;
			double encBCoeffC;
			double encAPos;
			double encBPos;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
			unsigned char reverseMovement;
		} TVMRotConstants;

		struct
		{
			double gaugeSensACoeffB;
			double gaugeSensACoeffC;
			double gaugeSensBCoeffB;
			double gaugeSensBCoeffC;
			double gaugeSensAWeight;
			double gaugeSensBWeight;
			double intBrakeRemDelay;
			double intBrakeApplDelay;
		} LDMMMConstants;
}; //struct mechConstants

struct singleMechInfo
{
	uint16_t statusWord;
	int16_t frequency;
	double encoderChA;
	double encoderChB;
	unsigned int encoderChARAW;
	unsigned int encoderChBRAW;
	double gaugeSensChA;
	double gaugeSensChB;
	unsigned short gaugeSensChARAW;
	unsigned short gaugeSensChBRAW;
	QList<discSignalStatusStruct> discretSignals;

		singleMechInfo():
            statusWord(0),
            frequency(0),
            encoderChA(0),
            encoderChB(0),
            encoderChARAW(0),
            encoderChBRAW(0),
            gaugeSensChA(0),
            gaugeSensChB(0),
            gaugeSensChARAW(0),
            gaugeSensChBRAW(0)
            {}

	void clear()
	{
            statusWord = 0;
            frequency = 0;
            encoderChA = 0;
            encoderChB = 0;
            encoderChARAW = 0;
            encoderChBRAW = 0;
            gaugeSensChA = 0;
            gaugeSensChB = 0;
            gaugeSensChARAW = 0;
            gaugeSensChBRAW = 0;
            discretSignals.clear();
	}
}; //struct singleMechInfo

struct allMechInfo
{
	singleMechInfo bridge;
	singleMechInfo trolley;
	singleMechInfo FAG;
	singleMechInfo ARG;
	singleMechInfo MMRot;
	singleMechInfo TVM;
	singleMechInfo TVMRot;
	singleMechInfo LDMMM;
	singleMechInfo discSignals;
}; //struct allMechInfo

namespace mech
{
	enum mechType
	{
		voidMech	= 0,
		bridge		= 1,
		trolley		= 2,
		FAG			= 3,
		ARG			= 8,
		MMRot		= 4,
		TVM			= 6,
		TVMRot		= 7,
		LDMMM		= 9
	}; //enum mechType

	enum mechChannel
	{
		noChannel	= 0,
		channelA	= 1,
		channelB	= 2
	}; //enum mechChannel

	namespace mechState
	{
		enum state
		{
				running = 0x507,
				waiting = 0x206,
				quickStop = 0x221
		};

		enum ctrlWord
		{
				motionStart = 0x0006,
				motionStop = 0x0000
		};
	} //namespace mechState
} //namespace mech

#endif // MECHSTRUCT_H

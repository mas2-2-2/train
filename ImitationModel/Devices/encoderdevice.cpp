#include "encoderdevice.h"

encoderDevice::encoderDevice(QObject *parent, double initValue) : QObject(parent)
{
	chValue = 0;
	coeffB = 1;
	coeffC = 0;
	setPosition(initValue);
}

encoderDevice::~encoderDevice()
{

}

void encoderDevice::setPosition(double pos)
{
	double dValue = (pos - coeffC) / coeffB;
	rawValue = valueFromDouble(dValue);
	mmValue = valueToDouble(rawValue) * coeffB + coeffC;
}

void encoderDevice::setSpeed(double spdMperSec)
{
	if (spdMperSec < 0)
	{
		chValue = (int)valueFromDouble((-1) * spdMperSec * SPEED_CONVERT_TO_ENCODER);
		chValue *= -1;
	}
	else
	{
		chValue = (int)valueFromDouble(spdMperSec * SPEED_CONVERT_TO_ENCODER);
	}

}

void encoderDevice::setCoeff(double encCoeffB, double encCoeffC)
{
	coeffB = encCoeffB;
	coeffC = encCoeffC;
}

double encoderDevice::getMPosition()
{
	return mmValue;
}

unsigned int encoderDevice::getRPosition()
{
	return rawValue;
}

void encoderDevice::updateValue()
{
	rawValue += chValue;
	mmValue = valueToDouble(rawValue) * coeffB + coeffC;
}

unsigned int encoderDevice::valueFromDouble(double dValue)
{
	int sign;
	unsigned int tmp = 0, result = 0;
	unsigned short int whole = 0, fraq = 0;

	if (dValue >= 0) sign = 0;
	else sign = 1;

	if (sign) dValue *= -1;

	whole= (unsigned int)dValue;
	fraq = (unsigned short int)((dValue-(double)((int)dValue))*(double)0x2000);

	if (sign)
	{
		tmp = (whole << 13) | (fraq & 0x1FFF);
		tmp = 0x01FFFFFF - tmp + 1;
		whole = (tmp & 0x01FFE000)>>13;
		fraq = (tmp & 0x00001FFF);
	}

	result |= whole;
	result = result << 13;
	result |= fraq;

	return result;
}

double encoderDevice::valueToDouble(unsigned int rValue)
{
	unsigned short int whole = 0, fraq = 0;

	whole = rValue >> 13;
	fraq = rValue & 0x1FFF;

	if((whole & 0x8000) == 0)
	{
		return (double)(whole & 0x7FFF) + (double)(fraq)/(double)(0x2000);
	}
	else
	{
		return -((double)((whole & 0x7FFF) ^ 0x7FFF) + (double)(((fraq) ^ 0x1FFF) + 1) / (double)(0x2000));
	}
}

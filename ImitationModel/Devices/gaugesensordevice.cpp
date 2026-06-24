#include "gaugesensordevice.h"

gaugeSensorDevice::gaugeSensorDevice(QObject *parent) : QObject(parent)
{
	rawValue = 0;
	weight = 0;
}

gaugeSensorDevice::~gaugeSensorDevice()
{

}

void gaugeSensorDevice::setCoeff(double gaugeCoeffB, double gaugeCoeffC)
{
	coeffB = gaugeCoeffB;
	coeffC = gaugeCoeffC;
}

void gaugeSensorDevice::setWeight(double targetWeight)
{
	rawValue = (weight - coeffC) / coeffB;
	weight = targetWeight;
}

double gaugeSensorDevice::getWeight()
{
	return weight;
}

unsigned short gaugeSensorDevice::getRAW()
{
	return rawValue;
}

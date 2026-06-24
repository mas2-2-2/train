#ifndef GAUGESENSORDEVICE_H
#define GAUGESENSORDEVICE_H

#include <QObject>
#include "../imitmodelstructdef.h"

class gaugeSensorDevice : public QObject
{
	Q_OBJECT

	public:
		explicit gaugeSensorDevice(QObject *parent = nullptr);
		~gaugeSensorDevice();

		void setWeight(double targetWeight);
		void setCoeff(double encCoeffB, double encCoeffC);

		double getWeight();
		unsigned short getRAW();

	private:
		unsigned short rawValue;
		double weight;
		double coeffB;
		double coeffC;
};

#endif // GAUGESENSORDEVICE_H

#ifndef ENCODERDEVICE_H
#define ENCODERDEVICE_H

#include <QObject>
#include "../imitmodelstructdef.h"

class encoderDevice : public QObject
{
	Q_OBJECT

	public:
		explicit encoderDevice(QObject *parent = nullptr, double initValue = 0);
		~encoderDevice();

		void setPosition(double pos);
		void setSpeed(double spdMperSec);
		void setCoeff(double encCoeffB, double encCoeffC);

		double getMPosition();
		unsigned int getRPosition();

	private:
		unsigned int rawValue;
		int chValue;
		double mmValue;
		double coeffB;
		double coeffC;

		unsigned int valueFromDouble(double dValue);
		double valueToDouble(unsigned int rValue);

	public slots:
		void updateValue();
};

#endif // ENCODERDEVICE_H

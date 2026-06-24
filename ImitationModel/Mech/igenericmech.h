#ifndef IGENERICMECH_H
#define IGENERICMECH_H

#include <QObject>
#include <QMap>
#include <QDebug>
#include "../Headers/mechstruct.h"
#include "../Devices/encoderdevice.h"
#include "../Devices/gaugesensordevice.h"
#include "../Devices/genericdiscretsignal.h"

class IGenericMech : public QObject
{
	Q_OBJECT

	public:
		explicit IGenericMech(QObject *parent = nullptr);
		virtual ~IGenericMech() {}

		virtual void updateConstants(mechConstants *constants) = 0;
		virtual void setDiscSigSett(discSignalSettTemplate *signalSettings) = 0;
		virtual void setMovement(uint16_t controlWord, int16_t freq) = 0;
		virtual void setPosition(double posChA, double posChB) = 0;
		virtual void setWeight(double weightChA, double weightChB) = 0;
		virtual void setDiscSigState(unsigned int sigID, bool level) = 0;
		virtual void setDiscSigPermState(unsigned int sigID, bool level) = 0;
		virtual void updateMechInfo() = 0;
};

#endif // IGENERICMECH_H

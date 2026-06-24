#ifndef FAGMECH_H
#define FAGMECH_H

#include "igenericmech.h"
#include "argmech.h"

class FAGMech : public IGenericMech
{
	Q_OBJECT

	public:
		FAGMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr, QObject *argPointer);
		~FAGMech();

		void updateConstants(mechConstants *constants) override;
		void setDiscSigSett(discSignalSettTemplate *signalSettings) override;
		void setMovement(uint16_t controlWord, int16_t freq) override;
		void setPosition(double posChA, double posChB) override;
		void setWeight(double weightChA, double weightChB) override;
		void setDiscSigState(unsigned int sigID, bool level) override;
		void setDiscSigPermState(unsigned int sigID, bool level) override;
		void updateMechInfo() override;

	private:
		mech::mechState::state selfState;
		singleMechInfo *selfInfo;
		encoderDevice *encoderA;
		encoderDevice *encoderB;
		gaugeSensorDevice *gaugeSensorA;
		gaugeSensorDevice *gaugeSensorB;
		ARGMech *argPtr;

		genericDiscretSignal *driveCB;
		genericDiscretSignal *intBrakeCB;
		genericDiscretSignal *fanCB;
		genericDiscretSignal *driveFault;
		genericDiscretSignal *intBrakeDisengagedChA;
		genericDiscretSignal *intBrakeDisengagedChB;
		genericDiscretSignal *intBrakeDisengagedRM;
		genericDiscretSignal *extBrakeDisengagedChA;
		genericDiscretSignal *extBrakeDisengagedChB;
		genericDiscretSignal *extBrakeDisengagedRM;
		genericDiscretSignal *manualModeSwitchChA;
		genericDiscretSignal *manualModeSwitchChB;
		genericDiscretSignal *topPositionChA;
		genericDiscretSignal *topPositionChB;
		genericDiscretSignal *transportPositionChA;
		genericDiscretSignal *transportPositionChB;
		genericDiscretSignal *minimalSpeedZoneChA;
		genericDiscretSignal *minimalSpeedZoneChB;

		QMap<unsigned int, genericDiscretSignal *> discSignals;

		int16_t frequency;

		double targetSpeed;
		double currentSpeed;
		double acceleration;
		double accelerationCoef;
		double spdToFreqCoeff;
		double delayIntBrakeRem;
		double delayIntBrakeAppl;
		bool reverseState;

		void makeDiscSignals();

	public slots:

	private slots:
		void mechRoutineWork();
		void pullBrakesUp();
		void pushBrakesDown();
};

#endif // FAGMECH_H

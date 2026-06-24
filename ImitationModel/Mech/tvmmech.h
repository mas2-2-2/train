#ifndef TVMMECH_H
#define TVMMECH_H

#include "igenericmech.h"

class TVMMech : public IGenericMech
{
	Q_OBJECT

	public:
		TVMMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~TVMMech();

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

		genericDiscretSignal *driveCB;
		genericDiscretSignal *intBrakeCB;
		genericDiscretSignal *fanCB;
		genericDiscretSignal *driveFault;
		genericDiscretSignal *topPositionChA;
		genericDiscretSignal *topPositionChB;
		genericDiscretSignal *transportPositionChA;
		genericDiscretSignal *transportPositionChB;
		genericDiscretSignal *ropeSlackChA;
		genericDiscretSignal *ropeSlackChB;
		genericDiscretSignal *ropeTensionChA;
		genericDiscretSignal *ropeTensionChB;
		genericDiscretSignal *cableSlackChA;
		genericDiscretSignal *cableSlackChB;
		genericDiscretSignal *intBrakeDisengaged;
		genericDiscretSignal *extBrakeDisengagedChA;
		genericDiscretSignal *extBrakeDisengagedChB;
		genericDiscretSignal *extBrakeDisengagedRM;
		genericDiscretSignal *manualModeSwitchChA;
		genericDiscretSignal *manualModeSwitchChB;

		QMap<unsigned int, genericDiscretSignal *> discSignals;

		int16_t frequency;

		double targetSpeed;
		double currentSpeed;
		double acceleration;
		double accelerationCoef;
		double spdToFreqCoeff;
		double fakeWeight;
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

#endif // TVMMECH_H

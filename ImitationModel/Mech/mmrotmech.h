#ifndef MMROTMECH_H
#define MMROTMECH_H

#include "igenericmech.h"

class MMRotMech : public IGenericMech
{
	Q_OBJECT

	public:
		MMRotMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~MMRotMech();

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
		genericDiscretSignal *driveFault;
		genericDiscretSignal *limitSwitchAngle0ChA;
		genericDiscretSignal *limitSwitchAngleMore50ChA;
		genericDiscretSignal *limitSwitchAngleLess50ChA;
		genericDiscretSignal *limitSwitchAngle0ChB;
		genericDiscretSignal *limitSwitchAngleMore50ChB;
		genericDiscretSignal *limitSwitchAngleLess50ChB;
		genericDiscretSignal *intBrakeDisengaged;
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

#endif // MMROTMECH_H

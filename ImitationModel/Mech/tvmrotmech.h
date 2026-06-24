#ifndef TVMROTMECH_H
#define TVMROTMECH_H

#include "igenericmech.h"

class TVMRotMech : public IGenericMech
{
	Q_OBJECT

	public:
		TVMRotMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~TVMRotMech();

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
		genericDiscretSignal *limitSwitchAngleLess0ChA;
		genericDiscretSignal *limitSwitchAngleLess0ChB;
		genericDiscretSignal *limitSwitchAngleMore315ChA;
		genericDiscretSignal *limitSwitchAngleMore315ChB;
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

#endif // TVMROTMECH_H

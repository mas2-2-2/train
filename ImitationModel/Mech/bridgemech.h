#ifndef BRIDGEMECH_H
#define BRIDGEMECH_H

#include "igenericmech.h"

class bridgeMech : public IGenericMech
{
	Q_OBJECT

	public:
		bridgeMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~bridgeMech();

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
		genericDiscretSignal *limitSwitchAxis2ChA;
		genericDiscretSignal *limitSwitchAxis2ChB;
		genericDiscretSignal *limitSwitchAxis4ChA;
		genericDiscretSignal *limitSwitchAxis4ChB;
		genericDiscretSignal *intBrakeDisengagedChA;
		genericDiscretSignal *intBrakeDisengagedChB;
		genericDiscretSignal *intBrakeDisengagedRM;
		genericDiscretSignal *manualModeSwitchChA;
		genericDiscretSignal *manualModeSwitchChB;
		genericDiscretSignal *seismicBrake1YB1CB;
		genericDiscretSignal *seismicBrake1YB2CB;
		genericDiscretSignal *seismicBrake1YB3CB;
		genericDiscretSignal *seismicBrake1YB4CB;
		genericDiscretSignal *seismicBrake1YB1NOChA;
		genericDiscretSignal *seismicBrake1YB1NCChA;
		genericDiscretSignal *seismicBrake1YB1NOChB;
		genericDiscretSignal *seismicBrake1YB1NCChB;
		genericDiscretSignal *seismicBrake1YB2NOChA;
		genericDiscretSignal *seismicBrake1YB2NCChA;
		genericDiscretSignal *seismicBrake1YB2NOChB;
		genericDiscretSignal *seismicBrake1YB2NCChB;
		genericDiscretSignal *seismicBrake1YB3NOChA;
		genericDiscretSignal *seismicBrake1YB3NCChA;
		genericDiscretSignal *seismicBrake1YB3NOChB;
		genericDiscretSignal *seismicBrake1YB3NCChB;
		genericDiscretSignal *seismicBrake1YB4NOChA;
		genericDiscretSignal *seismicBrake1YB4NCChA;
		genericDiscretSignal *seismicBrake1YB4NOChB;
		genericDiscretSignal *seismicBrake1YB4NCChB;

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

#endif // BRIDGEMECH_H

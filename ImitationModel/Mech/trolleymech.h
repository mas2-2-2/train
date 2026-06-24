#ifndef TROLLEYMECH_H
#define TROLLEYMECH_H

#include "igenericmech.h"

class trolleyMech : public IGenericMech
{
	Q_OBJECT

	public:
		trolleyMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~trolleyMech() override;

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
		genericDiscretSignal *limitSwitchAxis1ChA;
		genericDiscretSignal *limitSwitchAxis1ChB;
		genericDiscretSignal *limitSwitchAxis3ChA;
		genericDiscretSignal *limitSwitchAxis3ChB;
		genericDiscretSignal *intBrakeDisengagedChA;
		genericDiscretSignal *intBrakeDisengagedChB;
		genericDiscretSignal *intBrakeDisengagedRM;
		genericDiscretSignal *manualModeSwitchChA;
		genericDiscretSignal *manualModeSwitchChB;
		genericDiscretSignal *corridorAxis1ChA;
		genericDiscretSignal *corridorAxis2ChA;
		genericDiscretSignal *corridorAxis1ChB;
		genericDiscretSignal *corridorAxis2ChB;
		genericDiscretSignal *seismicBrake2YB1CB;
		genericDiscretSignal *seismicBrake2YB2CB;
		genericDiscretSignal *seismicBrake2YB3CB;
		genericDiscretSignal *seismicBrake2YB4CB;
		genericDiscretSignal *seismicBrake2YB1NOChA;
		genericDiscretSignal *seismicBrake2YB1NCChA;
		genericDiscretSignal *seismicBrake2YB1NOChB;
		genericDiscretSignal *seismicBrake2YB1NCChB;
		genericDiscretSignal *seismicBrake2YB2NOChA;
		genericDiscretSignal *seismicBrake2YB2NCChA;
		genericDiscretSignal *seismicBrake2YB2NOChB;
		genericDiscretSignal *seismicBrake2YB2NCChB;
		genericDiscretSignal *seismicBrake2YB3NOChA;
		genericDiscretSignal *seismicBrake2YB3NCChA;
		genericDiscretSignal *seismicBrake2YB3NOChB;
		genericDiscretSignal *seismicBrake2YB3NCChB;
		genericDiscretSignal *seismicBrake2YB4NOChA;
		genericDiscretSignal *seismicBrake2YB4NCChA;
		genericDiscretSignal *seismicBrake2YB4NOChB;
		genericDiscretSignal *seismicBrake2YB4NCChB;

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

#endif // TROLLEYMECH_H

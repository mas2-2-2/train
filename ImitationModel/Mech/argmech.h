#ifndef ARGMECH_H
#define ARGMECH_H

#include "igenericmech.h"

class ARGMech : public IGenericMech
{
	Q_OBJECT

	public:
		ARGMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr);
		~ARGMech();

		void updateConstants(mechConstants *constants) override;
		void setDiscSigSett(discSignalSettTemplate *signalSettings) override;
		void setMovement(uint16_t controlWord, int16_t freq) override;
		void setPosition(double posChA, double posChB) override;
		void setWeight(double weightChA, double weightChB) override;
		void setDiscSigState(unsigned int sigID, bool level) override;
		void setDiscSigPermState(unsigned int sigID, bool level) override;
		void updateMechInfo() override;
		void setFAGTask(double targetSpd);

	private:
		mech::mechState::state selfState;
		singleMechInfo *selfInfo;
		encoderDevice *encoderA;
		encoderDevice *encoderB;
		gaugeSensorDevice *gaugeSensorA;
		gaugeSensorDevice *gaugeSensorB;

		genericDiscretSignal *driveCB;
		genericDiscretSignal *intBrakeCB;
		genericDiscretSignal *fanCB;
		genericDiscretSignal *driveFault;
		genericDiscretSignal *intBrakeDisengaged;
		genericDiscretSignal *extBrakeDisengagedChA;
		genericDiscretSignal *extBrakeDisengagedChB;
		genericDiscretSignal *extBrakeDisengagedRM;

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
		bool isAnyTaskFromFAG;

		void makeDiscSignals();

	public slots:

	private slots:
		void mechRoutineWork();
		void pullBrakesUp();
		void pushBrakesDown();
};

#endif // ARGMECH_H

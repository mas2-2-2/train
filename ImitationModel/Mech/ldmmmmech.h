#ifndef LDMMMMECH_H
#define LDMMMMECH_H

#include "igenericmech.h"

class LDMMMMech : public IGenericMech
{
	Q_OBJECT

	public:
		LDMMMMech(singleMechInfo *mechInfoPtr);
		~LDMMMMech();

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
		gaugeSensorDevice *gaugeSensorA;
		gaugeSensorDevice *gaugeSensorB;

		genericDiscretSignal *drive1CB;
		genericDiscretSignal *drive2CB;
		genericDiscretSignal *intBrake1CB;
		genericDiscretSignal *intBrake2CB;
		genericDiscretSignal *intBrakeDisengagedDr1;
		genericDiscretSignal *intBrakeDisengagedDr2;
		genericDiscretSignal *topPositionDr1ChA;
		genericDiscretSignal *bottomPositionDr1ChA;
		genericDiscretSignal *topPositionDr2ChA;
		genericDiscretSignal *bottomPositionDr2ChA;
		genericDiscretSignal *topPositionDr1ChB;
		genericDiscretSignal *bottomPositionDr1ChB;
		genericDiscretSignal *topPositionDr2ChB;
		genericDiscretSignal *bottomPositionDr2ChB;

		QMap<unsigned int, genericDiscretSignal *> discSignals;

		int16_t frequency;

		double fakePosition;
		double delayIntBrakeRem;
		double delayIntBrakeAppl;
		bool reverseState;

		void makeDiscSignals();

	public slots:

	private slots:
		void pullBrakesUp();
		void pushBrakesDown();
};

#endif // LDMMMMECH_H

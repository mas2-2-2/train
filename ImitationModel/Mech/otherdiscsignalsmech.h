#ifndef OTHERDISCSIGNALSMECH_H
#define OTHERDISCSIGNALSMECH_H

#include "igenericmech.h"

class otherDiscSignalsMech : public IGenericMech
{
	Q_OBJECT

	public:
		otherDiscSignalsMech(singleMechInfo *mechInfoPtr);
		~otherDiscSignalsMech();

		void updateConstants(mechConstants *constants) override;
		void setDiscSigSett(discSignalSettTemplate *signalSettings) override;
		void setMovement(uint16_t controlWord, int16_t freq) override;
		void setPosition(double posChA, double posChB) override;
		void setWeight(double weightChA, double weightChB) override;
		void setDiscSigState(unsigned int sigID, bool level) override;
		void setDiscSigPermState(unsigned int sigID, bool level) override;
		void updateMechInfo() override;

	private:
		singleMechInfo *selfInfo;

		genericDiscretSignal *cabClosedDCC1;
		genericDiscretSignal *cabClosedDCC2;
		genericDiscretSignal *cabClosedPSC1;
		genericDiscretSignal *cabClosedPSC2;
		genericDiscretSignal *iriomPwrCtrlDCC1;
		genericDiscretSignal *iriomPwrCtrlDCC2;
		genericDiscretSignal *iriomPwrCtrlPSC1;
		genericDiscretSignal *iriomPwrCtrlPSC2;
		genericDiscretSignal *circBreakerRCCA;
		genericDiscretSignal *circBreakerRCCB;
		genericDiscretSignal *circBreakerEC;
		genericDiscretSignal *circBreakerIMSS;
		genericDiscretSignal *circBreakerSTS;
		genericDiscretSignal *circBreakerTVMS;
		genericDiscretSignal *circBreakerQF10_PSC1;
		genericDiscretSignal *circBreakerQF10_PSC2;
		genericDiscretSignal *circBreakerQF11_PSC1;
		genericDiscretSignal *circBreakerQF11_PSC2;
		genericDiscretSignal *circBreakerUPS_PSC1;
		genericDiscretSignal *circBreakerUPS_PSC2;
		genericDiscretSignal *circBreakerPLCRM_PSC1;
		genericDiscretSignal *circBreakerPLCRM_PSC2;
		genericDiscretSignal *circBreakerGV1_PSC1;
		genericDiscretSignal *circBreakerGV2_PSC1;
		genericDiscretSignal *circBreakerGV3_PSC1;
		genericDiscretSignal *circBreakerGV4_PSC1;
		genericDiscretSignal *circBreakerGV5_PSC1;
		genericDiscretSignal *circBreakerGV6_PSC1;
		genericDiscretSignal *circBreakerGV1_PSC2;
		genericDiscretSignal *circBreakerGV2_PSC2;
		genericDiscretSignal *circBreakerGV3_PSC2;
		genericDiscretSignal *circBreakerGV4_PSC2;
		genericDiscretSignal *circBreakerGV5_PSC2;
		genericDiscretSignal *circBreakerGV6_PSC2;
		genericDiscretSignal *voltCtrlIntBrakes;
		genericDiscretSignal *voltCtrlExtBrakes;
		genericDiscretSignal *voltCtrlPLC_PSC1;
		genericDiscretSignal *voltCtrlPLC_PSC2;
		genericDiscretSignal *voltCtrlDiscSens_PSC1;
		genericDiscretSignal *voltCtrlDiscSens_PSC2;
		genericDiscretSignal *voltCtrlRelSys_PSC1;
		genericDiscretSignal *voltCtrlRelSys_PSC2;
		genericDiscretSignal *emergStopRCCAChA;
		genericDiscretSignal *emergStopRCCAChB;
		genericDiscretSignal *emergStopRCCBChA;
		genericDiscretSignal *emergStopRCCBChB;
		genericDiscretSignal *emergStopPCCChA;
		genericDiscretSignal *emergStopPCCChB;
		genericDiscretSignal *emergStopRMCabChA;
		genericDiscretSignal *emergStopRMCabChB;
		genericDiscretSignal *repeaterFaultChA;
		genericDiscretSignal *repeaterFaultChB;
		genericDiscretSignal *sensPwrFaultChA;
		genericDiscretSignal *sensPwrFaultChB;
		genericDiscretSignal *cabClosedRMChA;
		genericDiscretSignal *cabClosedRMChB;
		genericDiscretSignal *cabClosedBridgeChA;
		genericDiscretSignal *cabClosedBridgeChB;
		genericDiscretSignal *cabClosedTrolleyChA;
		genericDiscretSignal *cabClosedTrolleyChB;
		genericDiscretSignal *SKNPChA;
		genericDiscretSignal *SKNPChB;
		genericDiscretSignal *seismicChA;
		genericDiscretSignal *seismicChB;
		genericDiscretSignal *fireChA;
		genericDiscretSignal *fireChB;
		genericDiscretSignal *SKNPFromPSC1;
		genericDiscretSignal *SKNPFromPSC2;
		genericDiscretSignal *seismicFromPSC1;
		genericDiscretSignal *seismicFromPSC2;
		genericDiscretSignal *fireFromPSC1;
		genericDiscretSignal *fireFromPSC2;
		genericDiscretSignal *crushChA;
		genericDiscretSignal *crushChB;
		genericDiscretSignal *CASSelfDiagnChA;
		genericDiscretSignal *CASSelfDiagnChB;

		QMap<unsigned int, genericDiscretSignal *> discSignals;

		void makeDiscSignals();

		uint16_t fakeCtrlWord;
		int16_t fakeFreq;
		double fakeAccel;
		double fakePos;
		double fakeWeight;

	public slots:

	private slots:
};

#endif // OTHERDISCSIGNALSMECH_H

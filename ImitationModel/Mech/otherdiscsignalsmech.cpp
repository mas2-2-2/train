#include "otherdiscsignalsmech.h"

otherDiscSignalsMech::otherDiscSignalsMech(singleMechInfo *mechInfoPtr)
{
	selfInfo = mechInfoPtr;
	makeDiscSignals();
}

otherDiscSignalsMech::~otherDiscSignalsMech()
{
	delete cabClosedDCC1;
	delete cabClosedDCC2;
	delete cabClosedPSC1;
	delete cabClosedPSC2;
	delete iriomPwrCtrlDCC1;
	delete iriomPwrCtrlDCC2;
	delete iriomPwrCtrlPSC1;
	delete iriomPwrCtrlPSC2;
	delete circBreakerRCCA;
	delete circBreakerRCCB;
	delete circBreakerEC;
	delete circBreakerIMSS;
	delete circBreakerSTS;
	delete circBreakerTVMS;
	delete circBreakerQF10_PSC1;
	delete circBreakerQF10_PSC2;
	delete circBreakerQF11_PSC1;
	delete circBreakerQF11_PSC2;
	delete circBreakerUPS_PSC1;
	delete circBreakerUPS_PSC2;
	delete circBreakerPLCRM_PSC1;
	delete circBreakerPLCRM_PSC2;
	delete circBreakerGV1_PSC1;
	delete circBreakerGV2_PSC1;
	delete circBreakerGV3_PSC1;
	delete circBreakerGV4_PSC1;
	delete circBreakerGV5_PSC1;
	delete circBreakerGV6_PSC1;
	delete circBreakerGV1_PSC2;
	delete circBreakerGV2_PSC2;
	delete circBreakerGV3_PSC2;
	delete circBreakerGV4_PSC2;
	delete circBreakerGV5_PSC2;
	delete circBreakerGV6_PSC2;
	delete voltCtrlIntBrakes;
	delete voltCtrlExtBrakes;
	delete voltCtrlPLC_PSC1;
	delete voltCtrlPLC_PSC2;
	delete voltCtrlDiscSens_PSC1;
	delete voltCtrlDiscSens_PSC2;
	delete voltCtrlRelSys_PSC1;
	delete voltCtrlRelSys_PSC2;
	delete emergStopRCCAChA;
	delete emergStopRCCAChB;
	delete emergStopRCCBChA;
	delete emergStopRCCBChB;
	delete emergStopPCCChA;
	delete emergStopPCCChB;
	delete emergStopRMCabChA;
	delete emergStopRMCabChB;
	delete repeaterFaultChA;
	delete repeaterFaultChB;
	delete sensPwrFaultChA;
	delete sensPwrFaultChB;
	delete cabClosedRMChA;
	delete cabClosedRMChB;
	delete cabClosedBridgeChA;
	delete cabClosedBridgeChB;
	delete cabClosedTrolleyChA;
	delete cabClosedTrolleyChB;
	delete SKNPChA;
	delete SKNPChB;
	delete seismicChA;
	delete seismicChB;
	delete fireChA;
	delete fireChB;
	delete SKNPFromPSC1;
	delete SKNPFromPSC2;
	delete seismicFromPSC1;
	delete seismicFromPSC2;
	delete fireFromPSC1;
	delete fireFromPSC2;
	delete crushChA;
	delete crushChB;
	delete CASSelfDiagnChA;
	delete CASSelfDiagnChB;
}

void otherDiscSignalsMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void otherDiscSignalsMech::updateConstants(mechConstants *constants)
{
	fakeAccel = constants->bridgeConstants.acceleration;
}

void otherDiscSignalsMech::setMovement(uint16_t controlWord, int16_t freq)
{
	fakeCtrlWord = controlWord;
	fakeFreq = freq;
}

void otherDiscSignalsMech::setPosition(double posChA, double posChB)
{
	fakePos = posChA + posChB;
}

void otherDiscSignalsMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void otherDiscSignalsMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void otherDiscSignalsMech::setDiscSigPermState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		if (level)
		{
			tmpDiscSig->setAlwaysUp(true);
			tmpDiscSig->setAlwaysDown(false);
		}
		else
		{
			tmpDiscSig->setAlwaysUp(false);
			tmpDiscSig->setAlwaysDown(true);
		}
	}
}

void otherDiscSignalsMech::updateMechInfo()
{
	selfInfo->clear();

	foreach (genericDiscretSignal *sig, discSignals)
	{
		selfInfo->discretSignals.append(sig->getStatus());
	}
}

void otherDiscSignalsMech::makeDiscSignals()
{
	cabClosedDCC1			= new genericDiscretSignal();
	cabClosedDCC2			= new genericDiscretSignal();
	cabClosedPSC1			= new genericDiscretSignal();
	cabClosedPSC2			= new genericDiscretSignal();
	iriomPwrCtrlDCC1		= new genericDiscretSignal();
	iriomPwrCtrlDCC2		= new genericDiscretSignal();
	iriomPwrCtrlPSC1		= new genericDiscretSignal();
	iriomPwrCtrlPSC2		= new genericDiscretSignal();
	circBreakerRCCA			= new genericDiscretSignal();
	circBreakerRCCB			= new genericDiscretSignal();
	circBreakerEC			= new genericDiscretSignal();
	circBreakerIMSS			= new genericDiscretSignal();
	circBreakerSTS			= new genericDiscretSignal();
	circBreakerTVMS			= new genericDiscretSignal();
	circBreakerQF10_PSC1	= new genericDiscretSignal();
	circBreakerQF10_PSC2	= new genericDiscretSignal();
	circBreakerQF11_PSC1	= new genericDiscretSignal();
	circBreakerQF11_PSC2	= new genericDiscretSignal();
	circBreakerUPS_PSC1		= new genericDiscretSignal();
	circBreakerUPS_PSC2		= new genericDiscretSignal();
	circBreakerPLCRM_PSC1	= new genericDiscretSignal();
	circBreakerPLCRM_PSC2	= new genericDiscretSignal();
	circBreakerGV1_PSC1		= new genericDiscretSignal();
	circBreakerGV2_PSC1		= new genericDiscretSignal();
	circBreakerGV3_PSC1		= new genericDiscretSignal();
	circBreakerGV4_PSC1		= new genericDiscretSignal();
	circBreakerGV5_PSC1		= new genericDiscretSignal();
	circBreakerGV6_PSC1		= new genericDiscretSignal();
	circBreakerGV1_PSC2		= new genericDiscretSignal();
	circBreakerGV2_PSC2		= new genericDiscretSignal();
	circBreakerGV3_PSC2		= new genericDiscretSignal();
	circBreakerGV4_PSC2		= new genericDiscretSignal();
	circBreakerGV5_PSC2		= new genericDiscretSignal();
	circBreakerGV6_PSC2		= new genericDiscretSignal();
	voltCtrlIntBrakes		= new genericDiscretSignal();
	voltCtrlExtBrakes		= new genericDiscretSignal();
	voltCtrlPLC_PSC1		= new genericDiscretSignal();
	voltCtrlPLC_PSC2		= new genericDiscretSignal();
	voltCtrlDiscSens_PSC1	= new genericDiscretSignal();
	voltCtrlDiscSens_PSC2	= new genericDiscretSignal();
	voltCtrlRelSys_PSC1		= new genericDiscretSignal();
	voltCtrlRelSys_PSC2		= new genericDiscretSignal();
	emergStopRCCAChA		= new genericDiscretSignal();
	emergStopRCCAChB		= new genericDiscretSignal();
	emergStopRCCBChA		= new genericDiscretSignal();
	emergStopRCCBChB		= new genericDiscretSignal();
	emergStopPCCChA			= new genericDiscretSignal();
	emergStopPCCChB			= new genericDiscretSignal();
	emergStopRMCabChA		= new genericDiscretSignal();
	emergStopRMCabChB		= new genericDiscretSignal();
	repeaterFaultChA		= new genericDiscretSignal();
	repeaterFaultChB		= new genericDiscretSignal();
	sensPwrFaultChA			= new genericDiscretSignal();
	sensPwrFaultChB			= new genericDiscretSignal();
	cabClosedRMChA			= new genericDiscretSignal();
	cabClosedRMChB			= new genericDiscretSignal();
	cabClosedBridgeChA		= new genericDiscretSignal();
	cabClosedBridgeChB		= new genericDiscretSignal();
	cabClosedTrolleyChA		= new genericDiscretSignal();
	cabClosedTrolleyChB		= new genericDiscretSignal();
	SKNPChA					= new genericDiscretSignal();
	SKNPChB					= new genericDiscretSignal();
	seismicChA				= new genericDiscretSignal();
	seismicChB				= new genericDiscretSignal();
	fireChA					= new genericDiscretSignal();
	fireChB					= new genericDiscretSignal();
	SKNPFromPSC1			= new genericDiscretSignal();
	SKNPFromPSC2			= new genericDiscretSignal();
	seismicFromPSC1			= new genericDiscretSignal();
	seismicFromPSC2			= new genericDiscretSignal();
	fireFromPSC1			= new genericDiscretSignal();
	fireFromPSC2			= new genericDiscretSignal();
	crushChA				= new genericDiscretSignal();
	crushChB				= new genericDiscretSignal();
	CASSelfDiagnChA			= new genericDiscretSignal();
	CASSelfDiagnChB			= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::DCC1CabinetClosed, cabClosedDCC1);
	discSignals.insert(localDatabaseInfo::signalID::DCC2CabinetClosed, cabClosedDCC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CabinetClosed, cabClosedPSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CabinetClosed, cabClosedPSC2);
	discSignals.insert(localDatabaseInfo::signalID::DCC1IRIOMInPowerCtrl, iriomPwrCtrlDCC1);
	discSignals.insert(localDatabaseInfo::signalID::DCC2IRIOMInPowerCtrl, iriomPwrCtrlDCC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1IRIOMInPowerCtrl, iriomPwrCtrlPSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2IRIOMInPowerCtrl, iriomPwrCtrlPSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerRCCA, circBreakerRCCA);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerRCCB, circBreakerRCCB);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerEC, circBreakerEC);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerIMSS, circBreakerIMSS);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerSTS, circBreakerSTS);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerTVMS, circBreakerTVMS);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerQF10, circBreakerQF10_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerQF10, circBreakerQF10_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerQF11, circBreakerQF11_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerQF11, circBreakerQF11_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerUPS, circBreakerUPS_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerUPS, circBreakerUPS_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerPLCRM, circBreakerPLCRM_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerPLCRM, circBreakerPLCRM_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV1, circBreakerGV1_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV2, circBreakerGV2_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV3, circBreakerGV3_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV4, circBreakerGV4_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV5, circBreakerGV5_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC1CircBreakerGV6, circBreakerGV6_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV1, circBreakerGV1_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV2, circBreakerGV2_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV3, circBreakerGV3_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV4, circBreakerGV4_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV5, circBreakerGV5_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC2CircBreakerGV6, circBreakerGV6_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1VoltCtrlIntBrakes, voltCtrlIntBrakes);
	discSignals.insert(localDatabaseInfo::signalID::PSC2VoltCtrlExtBrakes, voltCtrlExtBrakes);
	discSignals.insert(localDatabaseInfo::signalID::PSC1VoltCtrlPLC, voltCtrlPLC_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2VoltCtrlPLC, voltCtrlPLC_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1VoltCtrlDiscSens, voltCtrlDiscSens_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2VoltCtrlDiscSens, voltCtrlDiscSens_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::PSC1VoltCtrlRelSys, voltCtrlRelSys_PSC1);
	discSignals.insert(localDatabaseInfo::signalID::PSC2VoltCtrlRelSys, voltCtrlRelSys_PSC2);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRCCAChA, emergStopRCCAChA);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRCCAChB, emergStopRCCAChB);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRCCBChA, emergStopRCCBChA);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRCCBChB, emergStopRCCBChB);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopPCCChA, emergStopPCCChA);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopPCCChB, emergStopPCCChB);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRMCabinetsChA, emergStopRMCabChA);
	discSignals.insert(localDatabaseInfo::signalID::EmergStopRMCabinetsChB, emergStopRMCabChB);
	discSignals.insert(localDatabaseInfo::signalID::CANRepeaterFaultChA, repeaterFaultChA);
	discSignals.insert(localDatabaseInfo::signalID::CANRepeaterFaultChB, repeaterFaultChB);
	discSignals.insert(localDatabaseInfo::signalID::pwrFaultOfSensorsChA, sensPwrFaultChA);
	discSignals.insert(localDatabaseInfo::signalID::pwrFaultOfSensorsChB, sensPwrFaultChB);
	discSignals.insert(localDatabaseInfo::signalID::RMCabinetsAreClosedChA, cabClosedRMChA);
	discSignals.insert(localDatabaseInfo::signalID::RMCabinetsAreClosedChB, cabClosedRMChB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeCabinetIsClosedChA, cabClosedBridgeChA);
	discSignals.insert(localDatabaseInfo::signalID::bridgeCabinetIsClosedChB, cabClosedBridgeChB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyCabinetIsClosedChA, cabClosedTrolleyChA);
	discSignals.insert(localDatabaseInfo::signalID::trolleyCabinetIsClosedChB, cabClosedTrolleyChB);
	discSignals.insert(localDatabaseInfo::signalID::StopFromSKNPChA, SKNPChA);
	discSignals.insert(localDatabaseInfo::signalID::StopFromSKNPChB, SKNPChB);
	discSignals.insert(localDatabaseInfo::signalID::SeismicFromSIAZChA, seismicChA);
	discSignals.insert(localDatabaseInfo::signalID::SeismicFromSIAZChB, seismicChB);
	discSignals.insert(localDatabaseInfo::signalID::FireFromSAPPZChA, fireChA);
	discSignals.insert(localDatabaseInfo::signalID::FireFromSAPPZChB, fireChB);
	discSignals.insert(localDatabaseInfo::signalID::StopFromPSC1, SKNPFromPSC1);
	discSignals.insert(localDatabaseInfo::signalID::StopFromPSC2, SKNPFromPSC2);
	discSignals.insert(localDatabaseInfo::signalID::SeismicFromPSC1, seismicFromPSC1);
	discSignals.insert(localDatabaseInfo::signalID::SeismicFromPSC2, seismicFromPSC2);
	discSignals.insert(localDatabaseInfo::signalID::FireFromPSC1, fireFromPSC1);
	discSignals.insert(localDatabaseInfo::signalID::FireFromPSC2, fireFromPSC2);
	discSignals.insert(localDatabaseInfo::signalID::CrushFromCASChA, crushChA);
	discSignals.insert(localDatabaseInfo::signalID::CrushFromCASChB, crushChB);
	discSignals.insert(localDatabaseInfo::signalID::SelfDiagnosisCASChA, CASSelfDiagnChA);
	discSignals.insert(localDatabaseInfo::signalID::SelfDiagnosisCASChB, CASSelfDiagnChB);
}

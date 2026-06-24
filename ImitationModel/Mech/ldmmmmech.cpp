#include "ldmmmmech.h"

LDMMMMech::LDMMMMech(singleMechInfo *mechInfoPtr)
{
	selfState = mech::mechState::state::waiting;
	frequency = 0;
	reverseState = false;
	selfInfo = mechInfoPtr;
	gaugeSensorA = new gaugeSensorDevice(this);
	gaugeSensorB = new gaugeSensorDevice(this);
	makeDiscSignals();
}

LDMMMMech::~LDMMMMech()
{
	delete gaugeSensorA;
	delete gaugeSensorB;
	delete drive1CB;
	delete drive2CB;
	delete intBrake1CB;
	delete intBrake2CB;
	delete intBrakeDisengagedDr1;
	delete intBrakeDisengagedDr2;
	delete topPositionDr1ChA;
	delete bottomPositionDr1ChA;
	delete topPositionDr2ChA;
	delete bottomPositionDr2ChA;
	delete topPositionDr1ChB;
	delete bottomPositionDr1ChB;
	delete topPositionDr2ChB;
	delete bottomPositionDr2ChB;
}

void LDMMMMech::pullBrakesUp()
{
	intBrakeDisengagedDr1->setState(true);
	intBrakeDisengagedDr2->setState(true);
}

void LDMMMMech::pushBrakesDown()
{
	intBrakeDisengagedDr1->setState(false);
	intBrakeDisengagedDr2->setState(false);
}

void LDMMMMech::updateConstants(mechConstants *constants)
{
	delayIntBrakeRem = constants->LDMMMConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->LDMMMConstants.intBrakeApplDelay;
	gaugeSensorA->setCoeff(constants->LDMMMConstants.gaugeSensACoeffB, constants->LDMMMConstants.gaugeSensACoeffC);
	gaugeSensorB->setCoeff(constants->LDMMMConstants.gaugeSensBCoeffB, constants->LDMMMConstants.gaugeSensBCoeffC);
	gaugeSensorA->setWeight(constants->LDMMMConstants.gaugeSensAWeight);
	gaugeSensorB->setWeight(constants->LDMMMConstants.gaugeSensBWeight);
}

void LDMMMMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void LDMMMMech::setDiscSigPermState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		if (level)
		{
			tmpDiscSig->setAlwaysDown(true);
		}
		else
		{
			tmpDiscSig->setAlwaysDown(false);
		}
	}
}

void LDMMMMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		qDebug() << "[DriveMovement] LDMMM: ControlWord " << QVariant(controlWord).toString() << " "
												"Frequency " << QVariant(freq).toString() << " "
												"TargetSpd " << QVariant(freq).toString();
	}

	if (controlWord == mech::mechState::ctrlWord::motionStart)
	{
		selfState = mech::mechState::state::running;
		frequency = freq;
		QTimer::singleShot(delayIntBrakeRem, this, SLOT(pullBrakesUp()));
	}

	if (controlWord == mech::mechState::ctrlWord::motionStop)
	{
		selfState = mech::mechState::state::waiting;
		frequency = 0;
		QTimer::singleShot(delayIntBrakeAppl, this, SLOT(pushBrakesDown()));
	}
}

void LDMMMMech::setPosition(double posChA, double posChB)
{
	fakePosition = posChA + posChB;
}

void LDMMMMech::setWeight(double weightChA, double weightChB)
{
	gaugeSensorA->setWeight(weightChA);
	gaugeSensorB->setWeight(weightChB);
}

void LDMMMMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void LDMMMMech::updateMechInfo()
{
	selfInfo->clear();
	selfInfo->statusWord = selfState;
	selfInfo->frequency = frequency;
	selfInfo->gaugeSensChA = gaugeSensorA->getWeight();
	selfInfo->gaugeSensChARAW = gaugeSensorA->getRAW();
	selfInfo->gaugeSensChB = gaugeSensorB->getWeight();
	selfInfo->gaugeSensChBRAW = gaugeSensorB->getRAW();

	foreach (genericDiscretSignal *sig, discSignals)
	{
		selfInfo->discretSignals.append(sig->getStatus());
	}
}

void LDMMMMech::makeDiscSignals()
{
	drive1CB				= new genericDiscretSignal();
	drive2CB				= new genericDiscretSignal();
	intBrake1CB				= new genericDiscretSignal();
	intBrake2CB				= new genericDiscretSignal();
	intBrakeDisengagedDr1	= new genericDiscretSignal();
	intBrakeDisengagedDr2	= new genericDiscretSignal();
	topPositionDr1ChA		= new genericDiscretSignal();
	bottomPositionDr1ChA	= new genericDiscretSignal();
	topPositionDr2ChA		= new genericDiscretSignal();
	bottomPositionDr2ChA	= new genericDiscretSignal();
	topPositionDr1ChB		= new genericDiscretSignal();
	bottomPositionDr1ChB	= new genericDiscretSignal();
	topPositionDr2ChB		= new genericDiscretSignal();
	bottomPositionDr2ChB	= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::LDMMM1DriveCB, drive1CB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2DriveCB, drive2CB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1IntBrakeCB, intBrake1CB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2IntBrakeCB, intBrake2CB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1IntBrakeDisengaged, intBrakeDisengagedDr1);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2IntBrakeDisengaged, intBrakeDisengagedDr2);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1TopPositionChA, topPositionDr1ChA);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1BottomPositionChA, bottomPositionDr1ChA);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2TopPositionChA, topPositionDr2ChA);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2BottomPositionChA, bottomPositionDr2ChA);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1TopPositionChB, topPositionDr1ChB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM1BottomPositionChB, bottomPositionDr1ChB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2TopPositionChB, topPositionDr2ChB);
	discSignals.insert(localDatabaseInfo::signalID::LDMMM2BottomPositionChB, bottomPositionDr2ChB);
}

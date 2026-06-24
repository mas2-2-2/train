#include "trolleymech.h"

trolleyMech::trolleyMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
{
	selfState = mech::mechState::state::waiting;
	currentSpeed = 0;
	targetSpeed = 0;
	frequency = 0;
	reverseState = false;
	selfInfo = mechInfoPtr;
	encoderA = new encoderDevice(this, 0);
	encoderB = new encoderDevice(this, 0);
	makeDiscSignals();

	if (timerPtr != nullptr)
	{
		connect(timerPtr, SIGNAL(timeout()), encoderA, SLOT(updateValue()));
		connect(timerPtr, SIGNAL(timeout()), encoderB, SLOT(updateValue()));

		connect(timerPtr, SIGNAL(timeout()), this, SLOT(mechRoutineWork()));
	}
}

trolleyMech::~trolleyMech()
{
	delete encoderA;
	delete encoderB;
	delete driveCB;
	delete intBrakeCB;
	delete fanCB;
	delete driveFault;
	delete limitSwitchAxis1ChA;
	delete limitSwitchAxis1ChB;
	delete limitSwitchAxis3ChA;
	delete limitSwitchAxis3ChB;
	delete intBrakeDisengagedChA;
	delete intBrakeDisengagedChB;
	delete intBrakeDisengagedRM;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
	delete corridorAxis1ChA;
	delete corridorAxis2ChA;
	delete corridorAxis1ChB;
	delete corridorAxis2ChB;
	delete seismicBrake2YB1CB;
	delete seismicBrake2YB2CB;
	delete seismicBrake2YB3CB;
	delete seismicBrake2YB4CB;
	delete seismicBrake2YB1NOChA;
	delete seismicBrake2YB1NCChA;
	delete seismicBrake2YB1NOChB;
	delete seismicBrake2YB1NCChB;
	delete seismicBrake2YB2NOChA;
	delete seismicBrake2YB2NCChA;
	delete seismicBrake2YB2NOChB;
	delete seismicBrake2YB2NCChB;
	delete seismicBrake2YB3NOChA;
	delete seismicBrake2YB3NCChA;
	delete seismicBrake2YB3NOChB;
	delete seismicBrake2YB3NCChB;
	delete seismicBrake2YB4NOChA;
	delete seismicBrake2YB4NCChA;
	delete seismicBrake2YB4NOChB;
	delete seismicBrake2YB4NCChB;
}

void trolleyMech::mechRoutineWork()
{
	if (selfState == mech::mechState::state::waiting)
	{
		if (((currentSpeed < targetSpeed) && targetSpeed > 0) ||
			((currentSpeed > targetSpeed) && targetSpeed < 0))
		{
			selfState = mech::mechState::state::running;
			QTimer::singleShot(delayIntBrakeRem, this, SLOT(pullBrakesUp()));
		}
	}

	if (selfState == mech::mechState::state::running)
	{
		if (currentSpeed < targetSpeed)
		{
			if(intBrakeDisengagedChA->getCurrentState() || intBrakeDisengagedChB->getCurrentState() || intBrakeDisengagedRM->getCurrentState())
			{
				currentSpeed += acceleration * accelerationCoef;
			}

			if (currentSpeed >= targetSpeed)
			{
				if (targetSpeed == 0)
				{
					currentSpeed = 0;
					selfState = mech::mechState::state::waiting;
					QTimer::singleShot(delayIntBrakeAppl, this, SLOT(pushBrakesDown()));
				}
				else
				{
					currentSpeed = targetSpeed;
				}
			}
		}

		if (currentSpeed > targetSpeed)
		{
			if(intBrakeDisengagedChA->getCurrentState() || intBrakeDisengagedChB->getCurrentState() || intBrakeDisengagedRM->getCurrentState())
			{
				currentSpeed -= acceleration * accelerationCoef;
			}

			if (currentSpeed <= targetSpeed)
			{
				if (targetSpeed == 0)
				{
					currentSpeed = 0;
					selfState = mech::mechState::state::waiting;
					QTimer::singleShot(delayIntBrakeAppl, this, SLOT(pushBrakesDown()));
				}
				else
				{
					currentSpeed = targetSpeed;
				}
			}
		}

		encoderA->setSpeed(currentSpeed);
		encoderB->setSpeed(currentSpeed);
	}
}

void trolleyMech::pullBrakesUp()
{
	intBrakeDisengagedChA->setState(true);
	intBrakeDisengagedChB->setState(true);
	intBrakeDisengagedRM->setState(true);
}

void trolleyMech::pushBrakesDown()
{
	intBrakeDisengagedChA->setState(false);
	intBrakeDisengagedChB->setState(false);
	intBrakeDisengagedRM->setState(false);
}


void trolleyMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->trolleyConstants.acceleration;
	accelerationCoef = constants->trolleyConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->trolleyConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->trolleyConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->trolleyConstants.intBrakeApplDelay;
	if (constants->trolleyConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->trolleyConstants.encACoeffB, constants->trolleyConstants.encACoeffC);
	encoderB->setCoeff(constants->trolleyConstants.encBCoeffB, constants->trolleyConstants.encBCoeffC);
	encoderA->setPosition(constants->trolleyConstants.encAPos);
	encoderB->setPosition(constants->trolleyConstants.encBPos);
}

void trolleyMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void trolleyMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void trolleyMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] Trolley: ControlWord " << QVariant(controlWord).toString() << " "
												"Frequency " << QVariant(freq).toString() << " "
												"TargetSpd " << QVariant(tarSpd).toString();
	}

	if (controlWord == mech::mechState::ctrlWord::motionStart)
	{
		if (reverseState) { targetSpeed = freq / spdToFreqCoeff * (-1); }
		else { targetSpeed = freq / spdToFreqCoeff; }
		frequency = freq;
	}

	if (controlWord == mech::mechState::ctrlWord::motionStop)
	{
		targetSpeed = 0;
		frequency = 0;
	}
}

void trolleyMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void trolleyMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void trolleyMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void trolleyMech::updateMechInfo()
{
	selfInfo->clear();
	selfInfo->statusWord = selfState;
	selfInfo->frequency = frequency;
	selfInfo->encoderChA = encoderA->getMPosition();
	selfInfo->encoderChB = encoderB->getMPosition();
	selfInfo->encoderChARAW = encoderA->getRPosition();
	selfInfo->encoderChBRAW = encoderB->getRPosition();

	foreach (genericDiscretSignal *sig, discSignals)
	{
		selfInfo->discretSignals.append(sig->getStatus());
	}
}

void trolleyMech::makeDiscSignals()
{
	driveCB					= new genericDiscretSignal();
	intBrakeCB				= new genericDiscretSignal();
	fanCB					= new genericDiscretSignal();
	driveFault				= new genericDiscretSignal();
	limitSwitchAxis1ChA		= new genericDiscretSignal();
	limitSwitchAxis1ChB		= new genericDiscretSignal();
	limitSwitchAxis3ChA		= new genericDiscretSignal();
	limitSwitchAxis3ChB		= new genericDiscretSignal();
	intBrakeDisengagedChA	= new genericDiscretSignal();
	intBrakeDisengagedChB	= new genericDiscretSignal();
	intBrakeDisengagedRM	= new genericDiscretSignal();
	manualModeSwitchChA		= new genericDiscretSignal();
	manualModeSwitchChB		= new genericDiscretSignal();
	corridorAxis1ChA		= new genericDiscretSignal();
	corridorAxis1ChB		= new genericDiscretSignal();
	corridorAxis2ChA		= new genericDiscretSignal();
	corridorAxis2ChB		= new genericDiscretSignal();
	seismicBrake2YB1CB		= new genericDiscretSignal();
	seismicBrake2YB2CB		= new genericDiscretSignal();
	seismicBrake2YB3CB		= new genericDiscretSignal();
	seismicBrake2YB4CB		= new genericDiscretSignal();
	seismicBrake2YB1NOChA	= new genericDiscretSignal();
	seismicBrake2YB1NCChA	= new genericDiscretSignal();
	seismicBrake2YB1NOChB	= new genericDiscretSignal();
	seismicBrake2YB1NCChB	= new genericDiscretSignal();
	seismicBrake2YB2NOChA	= new genericDiscretSignal();
	seismicBrake2YB2NCChA	= new genericDiscretSignal();
	seismicBrake2YB2NOChB	= new genericDiscretSignal();
	seismicBrake2YB2NCChB	= new genericDiscretSignal();
	seismicBrake2YB3NOChA	= new genericDiscretSignal();
	seismicBrake2YB3NCChA	= new genericDiscretSignal();
	seismicBrake2YB3NOChB	= new genericDiscretSignal();
	seismicBrake2YB3NCChB	= new genericDiscretSignal();
	seismicBrake2YB4NOChA	= new genericDiscretSignal();
	seismicBrake2YB4NCChA	= new genericDiscretSignal();
	seismicBrake2YB4NOChB	= new genericDiscretSignal();
	seismicBrake2YB4NCChB	= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::trolleyDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyFanCB, fanCB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis1ChA, limitSwitchAxis1ChA);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis1ChB, limitSwitchAxis1ChB);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis3ChA, limitSwitchAxis3ChA);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis3ChB, limitSwitchAxis3ChB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChA, intBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChB, intBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedRM, intBrakeDisengagedRM);
	discSignals.insert(localDatabaseInfo::signalID::trolleyManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::trolleyManualModeSwitchChB, manualModeSwitchChB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyOnCorridorAxis1ChA, corridorAxis1ChA);
	discSignals.insert(localDatabaseInfo::signalID::trolleyOnCorridorAxis2ChA, corridorAxis2ChA);
	discSignals.insert(localDatabaseInfo::signalID::trolleyOnCorridorAxis1ChB, corridorAxis1ChB);
	discSignals.insert(localDatabaseInfo::signalID::trolleyOnCorridorAxis2ChB, corridorAxis2ChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB1CB, seismicBrake2YB1CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB2CB, seismicBrake2YB2CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB3CB, seismicBrake2YB3CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB4CB, seismicBrake2YB4CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB1NOChA, seismicBrake2YB1NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB1NCChA, seismicBrake2YB1NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB1NOChB, seismicBrake2YB1NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB1NCChB, seismicBrake2YB1NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB2NOChA, seismicBrake2YB2NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB2NCChA, seismicBrake2YB2NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB2NOChB, seismicBrake2YB2NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB2NCChB, seismicBrake2YB2NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB3NOChA, seismicBrake2YB3NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB3NCChA, seismicBrake2YB3NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB3NOChB, seismicBrake2YB3NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB3NCChB, seismicBrake2YB3NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB4NOChA, seismicBrake2YB4NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB4NCChA, seismicBrake2YB4NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB4NOChB, seismicBrake2YB4NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake2YB4NCChB, seismicBrake2YB4NCChB);
}

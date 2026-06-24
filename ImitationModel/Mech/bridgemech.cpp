#include "bridgemech.h"

bridgeMech::bridgeMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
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

bridgeMech::~bridgeMech()
{
	delete encoderA;
	delete encoderB;
	delete driveCB;
	delete intBrakeCB;
	delete fanCB;
	delete driveFault;
	delete limitSwitchAxis2ChA;
	delete limitSwitchAxis2ChB;
	delete limitSwitchAxis4ChA;
	delete limitSwitchAxis4ChB;
	delete intBrakeDisengagedChA;
	delete intBrakeDisengagedChB;
	delete intBrakeDisengagedRM;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
	delete seismicBrake1YB1CB;
	delete seismicBrake1YB2CB;
	delete seismicBrake1YB3CB;
	delete seismicBrake1YB4CB;
	delete seismicBrake1YB1NOChA;
	delete seismicBrake1YB1NCChA;
	delete seismicBrake1YB1NOChB;
	delete seismicBrake1YB1NCChB;
	delete seismicBrake1YB2NOChA;
	delete seismicBrake1YB2NCChA;
	delete seismicBrake1YB2NOChB;
	delete seismicBrake1YB2NCChB;
	delete seismicBrake1YB3NOChA;
	delete seismicBrake1YB3NCChA;
	delete seismicBrake1YB3NOChB;
	delete seismicBrake1YB3NCChB;
	delete seismicBrake1YB4NOChA;
	delete seismicBrake1YB4NCChA;
	delete seismicBrake1YB4NOChB;
	delete seismicBrake1YB4NCChB;
}

void bridgeMech::mechRoutineWork()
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

void bridgeMech::pullBrakesUp()
{
	intBrakeDisengagedChA->setState(true);
	intBrakeDisengagedChB->setState(true);
	intBrakeDisengagedRM->setState(true);
}

void bridgeMech::pushBrakesDown()
{
	intBrakeDisengagedChA->setState(false);
	intBrakeDisengagedChB->setState(false);
	intBrakeDisengagedRM->setState(false);
}

void bridgeMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->bridgeConstants.acceleration;
	accelerationCoef = constants->bridgeConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->bridgeConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->bridgeConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->bridgeConstants.intBrakeApplDelay;
	if (constants->bridgeConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->bridgeConstants.encACoeffB, constants->bridgeConstants.encACoeffC);
	encoderB->setCoeff(constants->bridgeConstants.encBCoeffB, constants->bridgeConstants.encBCoeffC);
	encoderA->setPosition(constants->bridgeConstants.encAPos);
	encoderB->setPosition(constants->bridgeConstants.encBPos);
}

void bridgeMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void bridgeMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] Bridge: ControlWord " << QVariant(controlWord).toString() << " "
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

void bridgeMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void bridgeMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void bridgeMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void bridgeMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void bridgeMech::updateMechInfo()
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

void bridgeMech::makeDiscSignals()
{
	driveCB					= new genericDiscretSignal();
	intBrakeCB				= new genericDiscretSignal();
	fanCB					= new genericDiscretSignal();
	driveFault				= new genericDiscretSignal();
	limitSwitchAxis2ChA		= new genericDiscretSignal();
	limitSwitchAxis2ChB		= new genericDiscretSignal();
	limitSwitchAxis4ChA		= new genericDiscretSignal();
	limitSwitchAxis4ChB		= new genericDiscretSignal();
	intBrakeDisengagedChA	= new genericDiscretSignal();
	intBrakeDisengagedChB	= new genericDiscretSignal();
	intBrakeDisengagedRM	= new genericDiscretSignal();
	manualModeSwitchChA		= new genericDiscretSignal();
	manualModeSwitchChB		= new genericDiscretSignal();
	seismicBrake1YB1CB		= new genericDiscretSignal();
	seismicBrake1YB2CB		= new genericDiscretSignal();
	seismicBrake1YB3CB		= new genericDiscretSignal();
	seismicBrake1YB4CB		= new genericDiscretSignal();
	seismicBrake1YB1NOChA	= new genericDiscretSignal();
	seismicBrake1YB1NCChA	= new genericDiscretSignal();
	seismicBrake1YB1NOChB	= new genericDiscretSignal();
	seismicBrake1YB1NCChB	= new genericDiscretSignal();
	seismicBrake1YB2NOChA	= new genericDiscretSignal();
	seismicBrake1YB2NCChA	= new genericDiscretSignal();
	seismicBrake1YB2NOChB	= new genericDiscretSignal();
	seismicBrake1YB2NCChB	= new genericDiscretSignal();
	seismicBrake1YB3NOChA	= new genericDiscretSignal();
	seismicBrake1YB3NCChA	= new genericDiscretSignal();
	seismicBrake1YB3NOChB	= new genericDiscretSignal();
	seismicBrake1YB3NCChB	= new genericDiscretSignal();
	seismicBrake1YB4NOChA	= new genericDiscretSignal();
	seismicBrake1YB4NCChA	= new genericDiscretSignal();
	seismicBrake1YB4NOChB	= new genericDiscretSignal();
	seismicBrake1YB4NCChB	= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::bridgeDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeFanCB, fanCB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis2ChA, limitSwitchAxis2ChA);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis2ChB, limitSwitchAxis2ChB);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis4ChA, limitSwitchAxis4ChA);
	discSignals.insert(localDatabaseInfo::signalID::limitSwitchAxis4ChB, limitSwitchAxis4ChB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChA, intBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChB, intBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedRM, intBrakeDisengagedRM);
	discSignals.insert(localDatabaseInfo::signalID::bridgeManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::bridgeManualModeSwitchChB, manualModeSwitchChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB1CB, seismicBrake1YB1CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB2CB, seismicBrake1YB2CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB3CB, seismicBrake1YB3CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB4CB, seismicBrake1YB4CB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB1NOChA, seismicBrake1YB1NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB1NCChA, seismicBrake1YB1NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB1NOChB, seismicBrake1YB1NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB1NCChB, seismicBrake1YB1NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB2NOChA, seismicBrake1YB2NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB2NCChA, seismicBrake1YB2NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB2NOChB, seismicBrake1YB2NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB2NCChB, seismicBrake1YB2NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB3NOChA, seismicBrake1YB3NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB3NCChA, seismicBrake1YB3NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB3NOChB, seismicBrake1YB3NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB3NCChB, seismicBrake1YB3NCChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB4NOChA, seismicBrake1YB4NOChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB4NCChA, seismicBrake1YB4NCChA);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB4NOChB, seismicBrake1YB4NOChB);
	discSignals.insert(localDatabaseInfo::signalID::seismicBrake1YB4NCChB, seismicBrake1YB4NCChB);
}

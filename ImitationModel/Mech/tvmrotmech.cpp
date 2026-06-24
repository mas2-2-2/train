#include "tvmrotmech.h"

TVMRotMech::TVMRotMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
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

TVMRotMech::~TVMRotMech()
{
	delete encoderA;
	delete encoderB;
	delete driveCB;
	delete intBrakeCB;
	delete driveFault;
	delete limitSwitchAngleLess0ChA;
	delete limitSwitchAngleLess0ChB;
	delete limitSwitchAngleMore315ChA;
	delete limitSwitchAngleMore315ChB;
	delete intBrakeDisengaged;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
}

void TVMRotMech::mechRoutineWork()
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
			currentSpeed += acceleration * accelerationCoef;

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
			currentSpeed -= acceleration * accelerationCoef;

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

void TVMRotMech::pullBrakesUp()
{
	intBrakeDisengaged->setState(true);
}

void TVMRotMech::pushBrakesDown()
{
	intBrakeDisengaged->setState(false);
}

void TVMRotMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->TVMRotConstants.acceleration;
	accelerationCoef = constants->TVMRotConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->TVMRotConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->TVMRotConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->TVMRotConstants.intBrakeApplDelay;
	if (constants->TVMRotConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->TVMRotConstants.encACoeffB, constants->TVMRotConstants.encACoeffC);
	encoderB->setCoeff(constants->TVMRotConstants.encBCoeffB, constants->TVMRotConstants.encBCoeffC);
	encoderA->setPosition(constants->TVMRotConstants.encAPos);
	encoderB->setPosition(constants->TVMRotConstants.encBPos);
}

void TVMRotMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void TVMRotMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void TVMRotMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] TVMRot: ControlWord " << QVariant(controlWord).toString() << " "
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

void TVMRotMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void TVMRotMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void TVMRotMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void TVMRotMech::updateMechInfo()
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

void TVMRotMech::makeDiscSignals()
{
	driveCB						= new genericDiscretSignal();
	intBrakeCB					= new genericDiscretSignal();
	driveFault					= new genericDiscretSignal();
	limitSwitchAngleLess0ChA	= new genericDiscretSignal();
	limitSwitchAngleMore315ChA	= new genericDiscretSignal();
	limitSwitchAngleLess0ChB	= new genericDiscretSignal();
	limitSwitchAngleMore315ChB	= new genericDiscretSignal();
	intBrakeDisengaged			= new genericDiscretSignal();
	manualModeSwitchChA			= new genericDiscretSignal();
	manualModeSwitchChB			= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::TVMRotDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotAngleLess0ChA, limitSwitchAngleLess0ChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotAngleLess0ChB, limitSwitchAngleLess0ChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotAngleMore315ChA, limitSwitchAngleMore315ChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotAngleMore315ChB, limitSwitchAngleMore315ChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotIntBrakeDisengaged, intBrakeDisengaged);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMRotManualModeSwitchChB, manualModeSwitchChB);
}

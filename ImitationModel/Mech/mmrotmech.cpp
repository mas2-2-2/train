#include "mmrotmech.h"

MMRotMech::MMRotMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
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

MMRotMech::~MMRotMech()
{
	delete encoderA;
	delete encoderB;
	delete driveCB;
	delete intBrakeCB;
	delete driveFault;
	delete limitSwitchAngle0ChA;
	delete limitSwitchAngleMore50ChA;
	delete limitSwitchAngleLess50ChA;
	delete limitSwitchAngle0ChB;
	delete limitSwitchAngleMore50ChB;
	delete limitSwitchAngleLess50ChB;
	delete intBrakeDisengaged;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
}

void MMRotMech::mechRoutineWork()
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
			if(intBrakeDisengaged->getCurrentState())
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
			if(intBrakeDisengaged->getCurrentState())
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

void MMRotMech::pullBrakesUp()
{
	intBrakeDisengaged->setState(true);
}

void MMRotMech::pushBrakesDown()
{
	intBrakeDisengaged->setState(false);
}

void MMRotMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->MMRotConstants.acceleration;
	accelerationCoef = constants->MMRotConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->MMRotConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->MMRotConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->MMRotConstants.intBrakeApplDelay;
	if (constants->MMRotConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->MMRotConstants.encACoeffB, constants->MMRotConstants.encACoeffC);
	encoderB->setCoeff(constants->MMRotConstants.encBCoeffB, constants->MMRotConstants.encBCoeffC);
	encoderA->setPosition(constants->MMRotConstants.encAPos);
	encoderB->setPosition(constants->MMRotConstants.encBPos);
}

void MMRotMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void MMRotMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void MMRotMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] MMRot: ControlWord " << QVariant(controlWord).toString() << " "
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

void MMRotMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void MMRotMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void MMRotMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void MMRotMech::updateMechInfo()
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

void MMRotMech::makeDiscSignals()
{
	driveCB						= new genericDiscretSignal();
	intBrakeCB					= new genericDiscretSignal();
	driveFault					= new genericDiscretSignal();
	limitSwitchAngle0ChA		= new genericDiscretSignal();
	limitSwitchAngleMore50ChA	= new genericDiscretSignal();
	limitSwitchAngleLess50ChA	= new genericDiscretSignal();
	limitSwitchAngle0ChB		= new genericDiscretSignal();
	limitSwitchAngleMore50ChB	= new genericDiscretSignal();
	limitSwitchAngleLess50ChB	= new genericDiscretSignal();
	intBrakeDisengaged			= new genericDiscretSignal();
	manualModeSwitchChA			= new genericDiscretSignal();
	manualModeSwitchChB			= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::MMRotDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::MMRotIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::MMRotDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngle0ChA, limitSwitchAngle0ChA);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngleMore50ChA, limitSwitchAngleMore50ChA);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngleLess50ChA, limitSwitchAngleLess50ChA);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngle0ChB, limitSwitchAngle0ChB);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngleMore50ChB, limitSwitchAngleMore50ChB);
	discSignals.insert(localDatabaseInfo::signalID::MMRotAngleLess50ChB, limitSwitchAngleLess50ChB);
	discSignals.insert(localDatabaseInfo::signalID::MMRotIntBrakeDisengaged, intBrakeDisengaged);
	discSignals.insert(localDatabaseInfo::signalID::MMRotManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::MMRotManualModeSwitchChB, manualModeSwitchChB);
}

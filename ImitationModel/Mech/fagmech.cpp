#include "fagmech.h"

FAGMech::FAGMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr, QObject *argPointer)
{
	selfState = mech::mechState::state::waiting;
	currentSpeed = 0;
	targetSpeed = 0;
	frequency = 0;
	reverseState = false;
	selfInfo = mechInfoPtr;
	argPtr = qobject_cast<ARGMech *> (argPointer);
	encoderA = new encoderDevice(this, 0);
	encoderB = new encoderDevice(this, 0);
	gaugeSensorA = new gaugeSensorDevice(this);
	gaugeSensorB = new gaugeSensorDevice(this);
	makeDiscSignals();

	if (timerPtr != nullptr)
	{
		connect(timerPtr, SIGNAL(timeout()), encoderA, SLOT(updateValue()));
		connect(timerPtr, SIGNAL(timeout()), encoderB, SLOT(updateValue()));

		connect(timerPtr, SIGNAL(timeout()), this, SLOT(mechRoutineWork()));
	}
}

FAGMech::~FAGMech()
{
	delete encoderA;
	delete encoderB;
	delete gaugeSensorA;
	delete gaugeSensorB;
	delete driveCB;
	delete intBrakeCB;
	delete fanCB;
	delete driveFault;
	delete intBrakeDisengagedChA;
	delete intBrakeDisengagedChB;
	delete intBrakeDisengagedRM;
	delete extBrakeDisengagedChA;
	delete extBrakeDisengagedChB;
	delete extBrakeDisengagedRM;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
	delete topPositionChA;
	delete topPositionChB;
	delete transportPositionChA;
	delete transportPositionChB;
	delete minimalSpeedZoneChA;
	delete minimalSpeedZoneChB;
}

void FAGMech::mechRoutineWork()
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
			if((intBrakeDisengagedChA->getCurrentState() || intBrakeDisengagedChB->getCurrentState() || intBrakeDisengagedRM->getCurrentState()) &&
				(extBrakeDisengagedChA->getCurrentState() || extBrakeDisengagedChB->getCurrentState() || extBrakeDisengagedRM->getCurrentState()))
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
			if((intBrakeDisengagedChA->getCurrentState() || intBrakeDisengagedChB->getCurrentState() || intBrakeDisengagedRM->getCurrentState()) &&
				(extBrakeDisengagedChA->getCurrentState() || extBrakeDisengagedChB->getCurrentState() || extBrakeDisengagedRM->getCurrentState()))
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

void FAGMech::pullBrakesUp()
{
	intBrakeDisengagedChA->setState(true);
	intBrakeDisengagedChB->setState(true);
	intBrakeDisengagedRM->setState(true);
}

void FAGMech::pushBrakesDown()
{
	intBrakeDisengagedChA->setState(false);
	intBrakeDisengagedChB->setState(false);
	intBrakeDisengagedRM->setState(false);
}

void FAGMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->FAGConstants.acceleration;
	accelerationCoef = constants->FAGConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->FAGConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->FAGConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->FAGConstants.intBrakeApplDelay;
	if (constants->FAGConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->FAGConstants.encACoeffB, constants->FAGConstants.encACoeffC);
	encoderB->setCoeff(constants->FAGConstants.encBCoeffB, constants->FAGConstants.encBCoeffC);
	gaugeSensorA->setCoeff(constants->FAGConstants.gaugeSensACoeffB, constants->FAGConstants.gaugeSensACoeffC);
	gaugeSensorB->setCoeff(constants->FAGConstants.gaugeSensBCoeffB, constants->FAGConstants.gaugeSensBCoeffC);
	encoderA->setPosition(constants->FAGConstants.encAPos);
	encoderB->setPosition(constants->FAGConstants.encBPos);
	gaugeSensorA->setWeight(constants->FAGConstants.gaugeSensAWeight);
	gaugeSensorB->setWeight(constants->FAGConstants.gaugeSensBWeight);
}

void FAGMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void FAGMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void FAGMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] FAG: ControlWord " << QVariant(controlWord).toString() << " "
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

	if (argPtr) argPtr->setFAGTask(targetSpeed);
}

void FAGMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void FAGMech::setWeight(double weightChA, double weightChB)
{
	gaugeSensorA->setWeight(weightChA);
	gaugeSensorB->setWeight(weightChB);
}

void FAGMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void FAGMech::updateMechInfo()
{
	selfInfo->clear();
	selfInfo->statusWord = selfState;
	selfInfo->frequency = frequency;
	selfInfo->encoderChA = encoderA->getMPosition();
	selfInfo->encoderChB = encoderB->getMPosition();
	selfInfo->encoderChARAW = encoderA->getRPosition();
	selfInfo->encoderChBRAW = encoderB->getRPosition();
	selfInfo->gaugeSensChA = gaugeSensorA->getWeight();
	selfInfo->gaugeSensChARAW = gaugeSensorA->getRAW();
	selfInfo->gaugeSensChB = gaugeSensorB->getWeight();
	selfInfo->gaugeSensChBRAW = gaugeSensorB->getRAW();

	foreach (genericDiscretSignal *sig, discSignals)
	{
		selfInfo->discretSignals.append(sig->getStatus());
	}
}

void FAGMech::makeDiscSignals()
{
	driveCB					= new genericDiscretSignal();
	intBrakeCB				= new genericDiscretSignal();
	fanCB					= new genericDiscretSignal();
	driveFault				= new genericDiscretSignal();
	intBrakeDisengagedChA	= new genericDiscretSignal();
	intBrakeDisengagedChB	= new genericDiscretSignal();
	intBrakeDisengagedRM	= new genericDiscretSignal();
	extBrakeDisengagedChA	= new genericDiscretSignal();
	extBrakeDisengagedChB	= new genericDiscretSignal();
	extBrakeDisengagedRM	= new genericDiscretSignal();
	manualModeSwitchChA		= new genericDiscretSignal();
	manualModeSwitchChB		= new genericDiscretSignal();
	topPositionChA			= new genericDiscretSignal();
	topPositionChB			= new genericDiscretSignal();
	transportPositionChA	= new genericDiscretSignal();
	transportPositionChB	= new genericDiscretSignal();
	minimalSpeedZoneChA		= new genericDiscretSignal();
	minimalSpeedZoneChB		= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::FAGDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::FAGIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::FAGFanCB, fanCB);
	discSignals.insert(localDatabaseInfo::signalID::FAGDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::FAGIntBrakeDisengagedChA, intBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGIntBrakeDisengagedChB, intBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::FAGIntBrakeDisengagedRM, intBrakeDisengagedRM);
	discSignals.insert(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChA, extBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChB, extBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::FAGExtBrakeDisengagedRM, extBrakeDisengagedRM);
	discSignals.insert(localDatabaseInfo::signalID::FAGManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGManualModeSwitchChB, manualModeSwitchChB);
	discSignals.insert(localDatabaseInfo::signalID::FAGTopPositionChA, topPositionChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGTopPositionChB, topPositionChB);
	discSignals.insert(localDatabaseInfo::signalID::FAGTransportPositionChA, transportPositionChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGTransportPositionChB, transportPositionChB);
	discSignals.insert(localDatabaseInfo::signalID::FAGMinimalSpeedZoneChA, minimalSpeedZoneChA);
	discSignals.insert(localDatabaseInfo::signalID::FAGMinimalSpeedZoneChB, minimalSpeedZoneChB);
}

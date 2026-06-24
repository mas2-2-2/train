#include "argmech.h"

ARGMech::ARGMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
{
	selfState = mech::mechState::state::waiting;
	currentSpeed = 0;
	targetSpeed = 0;
	frequency = 0;
	reverseState = false;
	isAnyTaskFromFAG = false;
	selfInfo = mechInfoPtr;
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

ARGMech::~ARGMech()
{
	delete encoderA;
	delete encoderB;
	delete gaugeSensorA;
	delete gaugeSensorB;
	delete driveCB;
	delete intBrakeCB;
	delete fanCB;
	delete driveFault;
	delete intBrakeDisengaged;
	delete extBrakeDisengagedChA;
	delete extBrakeDisengagedChB;
	delete extBrakeDisengagedRM;
}

void ARGMech::mechRoutineWork()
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
		if (isAnyTaskFromFAG)
		{
			if (currentSpeed < targetSpeed)
			{
				currentSpeed += acceleration * accelerationCoef;

				if (currentSpeed >= targetSpeed)
				{
					if (targetSpeed == 0)
					{
						currentSpeed = 0;
						isAnyTaskFromFAG = false;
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
						isAnyTaskFromFAG = false;
						selfState = mech::mechState::state::waiting;
						QTimer::singleShot(delayIntBrakeAppl, this, SLOT(pushBrakesDown()));
					}
					else
					{
						currentSpeed = targetSpeed;
					}
				}
			}
		}
		else
		{
			if (currentSpeed < targetSpeed)
			{
				if((intBrakeDisengaged->getCurrentState()) &&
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
				if((intBrakeDisengaged->getCurrentState()) &&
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
		}

		encoderA->setSpeed(currentSpeed);
		encoderB->setSpeed(currentSpeed);
	}
}

void ARGMech::pullBrakesUp()
{
	intBrakeDisengaged->setState(true);
}

void ARGMech::pushBrakesDown()
{
	intBrakeDisengaged->setState(false);
}

void ARGMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->ARGConstants.acceleration;
	accelerationCoef = constants->ARGConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->ARGConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->ARGConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->ARGConstants.intBrakeApplDelay;
	if (constants->ARGConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->ARGConstants.encACoeffB, constants->ARGConstants.encACoeffC);
	encoderB->setCoeff(constants->ARGConstants.encBCoeffB, constants->ARGConstants.encBCoeffC);
	gaugeSensorA->setCoeff(constants->ARGConstants.gaugeSensACoeffB, constants->ARGConstants.gaugeSensACoeffC);
	gaugeSensorB->setCoeff(constants->ARGConstants.gaugeSensBCoeffB, constants->ARGConstants.gaugeSensBCoeffC);
	encoderA->setPosition(constants->ARGConstants.encAPos);
	encoderB->setPosition(constants->ARGConstants.encBPos);
	gaugeSensorA->setWeight(constants->ARGConstants.gaugeSensAWeight);
	gaugeSensorB->setWeight(constants->ARGConstants.gaugeSensBWeight);
}

void ARGMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void ARGMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void ARGMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if ((frequency != freq) && (!isAnyTaskFromFAG))
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] ARG: ControlWord " << QVariant(controlWord).toString() << " "
												"Frequency " << QVariant(freq).toString() << " "
												"TargetSpd " << QVariant(tarSpd).toString();
	}

	if (!isAnyTaskFromFAG)
	{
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
}

void ARGMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void ARGMech::setWeight(double weightChA, double weightChB)
{
	gaugeSensorA->setWeight(weightChA);
	gaugeSensorB->setWeight(weightChB);
}

void ARGMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void ARGMech::updateMechInfo()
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

void ARGMech::setFAGTask(double targetSpd)
{
	if (targetSpd == 0)
	{
		targetSpeed = 0;
		frequency = 0;
	}
	else
	{
		isAnyTaskFromFAG = true;
		targetSpeed = targetSpd;
		frequency = targetSpeed * spdToFreqCoeff;
	}
}

void ARGMech::makeDiscSignals()
{
	driveCB					= new genericDiscretSignal();
	intBrakeCB				= new genericDiscretSignal();
	fanCB					= new genericDiscretSignal();
	driveFault				= new genericDiscretSignal();
	intBrakeDisengaged		= new genericDiscretSignal();
	extBrakeDisengagedChA	= new genericDiscretSignal();
	extBrakeDisengagedChB	= new genericDiscretSignal();
	extBrakeDisengagedRM	= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::ARGDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::ARGIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::ARGFanCB, fanCB);
	discSignals.insert(localDatabaseInfo::signalID::ARGDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::ARGIntBrakeDisengaged, intBrakeDisengaged);
	discSignals.insert(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChA, extBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChB, extBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::ARGExtBrakeDisengagedRM, extBrakeDisengagedRM);
}

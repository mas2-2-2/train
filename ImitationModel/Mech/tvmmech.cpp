#include "tvmmech.h"

TVMMech::TVMMech(QTimer *timerPtr, singleMechInfo *mechInfoPtr)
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

TVMMech::~TVMMech()
{
	delete encoderA;
	delete encoderB;

	delete driveCB;
	delete intBrakeCB;
	delete fanCB;
	delete driveFault;
	delete topPositionChA;
	delete topPositionChB;
	delete transportPositionChA;
	delete transportPositionChB;
	delete ropeSlackChA;
	delete ropeSlackChB;
	delete ropeTensionChA;
	delete ropeTensionChB;
	delete cableSlackChA;
	delete cableSlackChB;
	delete intBrakeDisengaged;
	delete extBrakeDisengagedChA;
	delete extBrakeDisengagedChB;
	delete extBrakeDisengagedRM;
	delete manualModeSwitchChA;
	delete manualModeSwitchChB;
}

void TVMMech::mechRoutineWork()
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

		encoderA->setSpeed(currentSpeed);
		encoderB->setSpeed(currentSpeed);
	}
}

void TVMMech::pullBrakesUp()
{
	intBrakeDisengaged->setState(true);
}

void TVMMech::pushBrakesDown()
{
	intBrakeDisengaged->setState(false);
}

void TVMMech::updateConstants(mechConstants *constants)
{
	acceleration = constants->TVMConstants.acceleration;
	accelerationCoef = constants->TVMConstants.accelerationCoefficient;
	spdToFreqCoeff = constants->TVMConstants.spdToFreqCoefficient;
	delayIntBrakeRem = constants->TVMConstants.intBrakeRemDelay;
	delayIntBrakeAppl = constants->TVMConstants.intBrakeApplDelay;
	if (constants->TVMConstants.reverseMovement) reverseState = true;
	encoderA->setCoeff(constants->TVMConstants.encACoeffB, constants->TVMConstants.encACoeffC);
	encoderB->setCoeff(constants->TVMConstants.encBCoeffB, constants->TVMConstants.encBCoeffC);
	encoderA->setPosition(constants->TVMConstants.encAPos);
	encoderB->setPosition(constants->TVMConstants.encBPos);
}

void TVMMech::setDiscSigSett(discSignalSettTemplate *signalSettings)
{
	if (discSignals.contains(signalSettings->sigID))
	{
		genericDiscretSignal *tmpSig = discSignals.value(signalSettings->sigID);
		tmpSig->setSettings(signalSettings);
	}
}

void TVMMech::setDiscSigPermState(unsigned int sigID, bool level)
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

void TVMMech::setMovement(uint16_t controlWord, int16_t freq)
{
	if (frequency != freq)
	{
		double tarSpd = freq / spdToFreqCoeff;
		qDebug() << "[DriveMovement] TVM: ControlWord " << QVariant(controlWord).toString() << " "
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

void TVMMech::setPosition(double posChA, double posChB)
{
	encoderA->setPosition(posChA);
	encoderB->setPosition(posChB);
}

void TVMMech::setWeight(double weightChA, double weightChB)
{
	fakeWeight = weightChA + weightChB;
}

void TVMMech::setDiscSigState(unsigned int sigID, bool level)
{
	if (discSignals.contains(sigID))
	{
		genericDiscretSignal *tmpDiscSig = discSignals.value(sigID);
		tmpDiscSig->setState(level);
	}
}

void TVMMech::updateMechInfo()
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

void TVMMech::makeDiscSignals()
{
	driveCB					= new genericDiscretSignal();
	intBrakeCB				= new genericDiscretSignal();
	fanCB					= new genericDiscretSignal();
	driveFault				= new genericDiscretSignal();
	topPositionChA			= new genericDiscretSignal();
	topPositionChB			= new genericDiscretSignal();
	transportPositionChA	= new genericDiscretSignal();
	transportPositionChB	= new genericDiscretSignal();
	ropeSlackChA			= new genericDiscretSignal();
	ropeSlackChB			= new genericDiscretSignal();
	ropeTensionChA			= new genericDiscretSignal();
	ropeTensionChB			= new genericDiscretSignal();
	cableSlackChA			= new genericDiscretSignal();
	cableSlackChB			= new genericDiscretSignal();
	intBrakeDisengaged		= new genericDiscretSignal();
	extBrakeDisengagedChA	= new genericDiscretSignal();
	extBrakeDisengagedChB	= new genericDiscretSignal();
	extBrakeDisengagedRM	= new genericDiscretSignal();
	manualModeSwitchChA		= new genericDiscretSignal();
	manualModeSwitchChB		= new genericDiscretSignal();

	discSignals.insert(localDatabaseInfo::signalID::TVMDriveCB, driveCB);
	discSignals.insert(localDatabaseInfo::signalID::TVMIntBrakeCB, intBrakeCB);
	discSignals.insert(localDatabaseInfo::signalID::TVMFanCB, fanCB);
	discSignals.insert(localDatabaseInfo::signalID::TVMDriveFault, driveFault);
	discSignals.insert(localDatabaseInfo::signalID::TVMTopPositionChA, topPositionChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMTopPositionChB, topPositionChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMTransportPositionChA, transportPositionChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMTransportPositionChB, transportPositionChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRopeSlackChA, ropeSlackChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMRopeSlackChB, ropeSlackChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMRopeTensionChA, ropeTensionChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMRopeTensionChB, ropeTensionChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMCableSlackChA, cableSlackChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMCableSlackChB, cableSlackChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMIntBrakeDisengaged, intBrakeDisengaged);
	discSignals.insert(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChA, extBrakeDisengagedChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChB, extBrakeDisengagedChB);
	discSignals.insert(localDatabaseInfo::signalID::TVMExtBrakeDisengagedRM, extBrakeDisengagedRM);
	discSignals.insert(localDatabaseInfo::signalID::TVMManualModeSwitchChA, manualModeSwitchChA);
	discSignals.insert(localDatabaseInfo::signalID::TVMManualModeSwitchChB, manualModeSwitchChB);
}

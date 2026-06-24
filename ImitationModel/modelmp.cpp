#include "modelmp.h"
#include <QSettings>
#include <QDebug>

extern TFromBfusPack txEthPack;
extern infoCSGU infoCSGUPack;

modelMP::modelMP(QObject *parent) : QObject(parent)
{
	timer = new QTimer;
	mechConst = new mechConstants;
	mechInfoPtr = new allMechInfo;
	constants = new modelConstants;
	iriomData = new IRIOMProcData;
	bridge= new bridgeMech(timer, &mechInfoPtr->bridge);
	trolley= new trolleyMech(timer, &mechInfoPtr->trolley);
	ARG = new ARGMech(timer, &mechInfoPtr->ARG);
	FAG = new FAGMech(timer, &mechInfoPtr->FAG, ARG);
	MMRot = new MMRotMech(timer, &mechInfoPtr->MMRot);
	TVM = new TVMMech(timer, &mechInfoPtr->TVM);
	TVMRot = new TVMRotMech(timer, &mechInfoPtr->TVMRot);
	LDMMM = new LDMMMMech(&mechInfoPtr->LDMMM);
	otherDiscSignals = new otherDiscSignalsMech(&mechInfoPtr->discSignals);

	localDB = QSqlDatabase::database("localDB");
	remoteDB = QSqlDatabase::database("remoteDB");
	localQuery = new QSqlQuery(localDB);
	remoteQuery = new QSqlQuery(remoteDB);
	prodQuery = new QSqlQuery(remoteDB);

	loadSettings();

	delete mechConst;

	icpconClient = new ModbusTCPClass(this);
	icpconInState.data = 0;
	icpconOutState.data = 0;

	tmpDiscList.append(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::bridgeIntBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::trolleyIntBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGIntBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGIntBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGIntBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::FAGExtBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::ARGIntBrakeDisengaged);
	tmpDiscList.append(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::ARGExtBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::MMRotIntBrakeDisengaged);
	tmpDiscList.append(localDatabaseInfo::signalID::TVMIntBrakeDisengaged);
	tmpDiscList.append(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChA);
	tmpDiscList.append(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChB);
	tmpDiscList.append(localDatabaseInfo::signalID::TVMExtBrakeDisengagedRM);
	tmpDiscList.append(localDatabaseInfo::signalID::TVMRotIntBrakeDisengaged);
	tmpDiscList.append(localDatabaseInfo::signalID::LDMMM1IntBrakeDisengaged);
	tmpDiscList.append(localDatabaseInfo::signalID::LDMMM2IntBrakeDisengaged);

	connect(timer, SIGNAL(timeout()), this, SLOT(procData()));
	connect(timer, SIGNAL(timeout()), icpconClient, SLOT(workCycle()));

	timer->start(TIMER_VALUE);
}

modelMP::~modelMP()
{
	timer->stop();
	disconnect(timer, SIGNAL(timeout()), this, SLOT(procData()));

	bridge->updateMechInfo();
	trolley->updateMechInfo();
	FAG->updateMechInfo();
	ARG->updateMechInfo();
	MMRot->updateMechInfo();
	TVM->updateMechInfo();
	TVMRot->updateMechInfo();
	LDMMM->updateMechInfo();
	otherDiscSignals->updateMechInfo();
	saveSettings();

	delete localQuery;
	delete remoteQuery;
	delete prodQuery;
	delete constants;
	delete bridge;
	delete trolley;
	delete FAG;
	delete ARG;
	delete MMRot;
	delete TVM;
	delete TVMRot;
	delete LDMMM;
	delete otherDiscSignals;
	delete mechInfoPtr;
	delete iriomData;
	delete icpconClient;
	delete timer;
}

void modelMP::setMechPos(mech::mechType typeMech, mech::mechChannel ch, double pos)
{
	switch (typeMech)
	{
		case mech::mechType::bridge:
		{
			if (ch == mech::mechChannel::channelA) bridge->setPosition(pos, mechInfoPtr->bridge.encoderChB);
			if (ch == mech::mechChannel::channelB) bridge->setPosition(mechInfoPtr->bridge.encoderChA, pos);
			break;
		}

		case mech::mechType::trolley:
		{
			if (ch == mech::mechChannel::channelA) trolley->setPosition(pos, mechInfoPtr->trolley.encoderChB);
			if (ch == mech::mechChannel::channelB) trolley->setPosition(mechInfoPtr->trolley.encoderChA, pos);
			break;
		}

		case mech::mechType::FAG:
		{
			if (ch == mech::mechChannel::channelA) FAG->setPosition(pos, mechInfoPtr->FAG.encoderChB);
			if (ch == mech::mechChannel::channelB) FAG->setPosition(mechInfoPtr->FAG.encoderChA, pos);
			break;
		}

		case mech::mechType::ARG:
		{
			if (ch == mech::mechChannel::channelA) ARG->setPosition(pos, mechInfoPtr->ARG.encoderChB);
			if (ch == mech::mechChannel::channelB) ARG->setPosition(mechInfoPtr->ARG.encoderChA, pos);
			break;
		}

		case mech::mechType::MMRot:
		{
			if (ch == mech::mechChannel::channelA) MMRot->setPosition(pos, mechInfoPtr->MMRot.encoderChB);
			if (ch == mech::mechChannel::channelB) MMRot->setPosition(mechInfoPtr->MMRot.encoderChA, pos);
			break;
		}

		case mech::mechType::TVM:
		{
			if (ch == mech::mechChannel::channelA) TVM->setPosition(pos, mechInfoPtr->TVM.encoderChB);
			if (ch == mech::mechChannel::channelB) TVM->setPosition(mechInfoPtr->TVM.encoderChA, pos);
			break;
		}

		case mech::mechType::TVMRot:
		{
			if (ch == mech::mechChannel::channelA) TVMRot->setPosition(pos, mechInfoPtr->TVMRot.encoderChB);
			if (ch == mech::mechChannel::channelB) TVMRot->setPosition(mechInfoPtr->TVMRot.encoderChA, pos);
			break;
		}

		default: break;
	}
}

void modelMP::setSingleDiscSignalState(unsigned int signalID, bool state)
{
	if (tmpDiscList.contains(signalID))
	{
		bridge->setDiscSigPermState(signalID, state);
		trolley->setDiscSigPermState(signalID, state);
		FAG->setDiscSigPermState(signalID, state);
		ARG->setDiscSigPermState(signalID, state);
		MMRot->setDiscSigPermState(signalID, state);
		TVM->setDiscSigPermState(signalID, state);
		TVMRot->setDiscSigPermState(signalID, state);
		LDMMM->setDiscSigPermState(signalID, state);
		otherDiscSignals->setDiscSigPermState(signalID, state);
	}
	else
	{
		bridge->setDiscSigState(signalID, state);
		trolley->setDiscSigState(signalID, state);
		FAG->setDiscSigState(signalID, state);
		ARG->setDiscSigState(signalID, state);
		MMRot->setDiscSigState(signalID, state);
		TVM->setDiscSigState(signalID, state);
		TVMRot->setDiscSigState(signalID, state);
		LDMMM->setDiscSigState(signalID, state);
		otherDiscSignals->setDiscSigState(signalID, state);
	}
}

void modelMP::getDiscSigState(QMap<QString, bool> *map)
{
	QList<discSignalStatusStruct> tmpList;
	tmpList.clear();

	bridge->updateMechInfo();
	trolley->updateMechInfo();
	FAG->updateMechInfo();
	ARG->updateMechInfo();
	MMRot->updateMechInfo();
	TVM->updateMechInfo();
	TVMRot->updateMechInfo();
	LDMMM->updateMechInfo();
	otherDiscSignals->updateMechInfo();

	tmpList.append(mechInfoPtr->bridge.discretSignals);
	tmpList.append(mechInfoPtr->trolley.discretSignals);
	tmpList.append(mechInfoPtr->FAG.discretSignals);
	tmpList.append(mechInfoPtr->ARG.discretSignals);
	tmpList.append(mechInfoPtr->MMRot.discretSignals);
	tmpList.append(mechInfoPtr->TVM.discretSignals);
	tmpList.append(mechInfoPtr->TVMRot.discretSignals);
	tmpList.append(mechInfoPtr->LDMMM.discretSignals);
	tmpList.append(mechInfoPtr->discSignals.discretSignals);

	foreach (discSignalStatusStruct sigStatus, tmpList)
	{
		map->insert(QString("discSig" + QVariant(sigStatus.id).toString()), sigStatus.state);
	}
}

void modelMP::procData()
{
	static unsigned char cnt = 0;

	if (cnt == 5) procWeightOnMech();
	procMDVV();

	///\todo Добавить нормальный вывод состояния связи с отображением в графике + запись в пакет аварийного стопа
	if (icpconClient->getConnectionState() == QModbusClient::State::ConnectedState)
	{
		icpconInState.data = icpconClient->getInputsState();
		icpconClient->setOutputsState(icpconOutState.data);

		if (icpconInState.fld.emergStopFromPCC) //TMP
		{
			qDebug() << "Emergancy stop on PCC is pressed";
		}
	}
	else
	{
		icpconInState.data = 0;
		icpconClient->setOutputsState(0);
	}

	bridge->setMovement(infoCSGUPack.DCC1.driveBridgeCtrlWord, infoCSGUPack.DCC1.driveBridgeFreq);
	trolley->setMovement(infoCSGUPack.DCC1.driveTrolleyCtrlWord, infoCSGUPack.DCC1.driveTrolleyFreq);
	FAG->setMovement(infoCSGUPack.DCC1.driveFAGCtrlWord, infoCSGUPack.DCC1.driveFAGFreq);
	ARG->setMovement(infoCSGUPack.DCC1.driveARGCtrlWord, infoCSGUPack.DCC1.driveARGFreq);
	MMRot->setMovement(infoCSGUPack.DCC1.driveMMRotCtrlWord, infoCSGUPack.DCC1.driveMMRotFreq);
	TVM->setMovement(infoCSGUPack.DCC1.driveTVMCtrlWord, infoCSGUPack.DCC1.driveTVMFreq);
	TVMRot->setMovement(infoCSGUPack.DCC1.driveTVMRotCtrlWord, infoCSGUPack.DCC1.driveTVMRotFreq);
	LDMMM->setMovement(infoCSGUPack.DCC1.driveLDMMMCtrlWord, infoCSGUPack.DCC1.driveLDMMMFreq);
	bridge->updateMechInfo();
	trolley->updateMechInfo();
	FAG->updateMechInfo();
	ARG->updateMechInfo();
	MMRot->updateMechInfo();
	TVM->updateMechInfo();
	TVMRot->updateMechInfo();
	LDMMM->updateMechInfo();
	otherDiscSignals->updateMechInfo();
	procDiscSignals();

	cnt++;
	if (cnt == 2) makeAndTransmitPCS1Pack();
	if (cnt == 5) makeAndTransmitPCS2Pack();
	if (cnt == 7) makeAndTransmitDCC1Pack();
	if (cnt == 10) makeAndTransmitDCC2Pack();

	if (cnt == 10) cnt = 0;
}

void modelMP::pullFAGExtBrakeUp()
{
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChA, true);
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChB, true);
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedRM, true);
}

void modelMP::pushFAGExtBrakeDown()
{
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChA, false);
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedChB, false);
	FAG->setDiscSigState(localDatabaseInfo::signalID::FAGExtBrakeDisengagedRM, false);
}

void modelMP::pullARGExtBrakeUp()
{
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChA, true);
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChB, true);
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedRM, true);
}

void modelMP::pushARGExtBrakeDown()
{
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChA, false);
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedChB, false);
	ARG->setDiscSigState(localDatabaseInfo::signalID::ARGExtBrakeDisengagedRM, false);
}

void modelMP::pullTVMExtBrakeUp()
{
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChA, true);
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChB, true);
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedRM, true);
}

void modelMP::pushTVMExtBrakeDown()
{
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChA, false);
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedChB, false);
	TVM->setDiscSigState(localDatabaseInfo::signalID::TVMExtBrakeDisengagedRM, false);
}

void modelMP::saveSettings()
{
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::bridgeEncoderA,
					mechInfoPtr->bridge.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::bridgeEncoderB,
					mechInfoPtr->bridge.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::trolleyEncoderA,
					mechInfoPtr->trolley.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::trolleyEncoderB,
					mechInfoPtr->trolley.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::FAGEncoderA,
					mechInfoPtr->FAG.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::FAGEncoderB,
					mechInfoPtr->FAG.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::FAGGaugeSensorA,
					mechInfoPtr->FAG.gaugeSensChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::FAGGaugeSensorB,
					mechInfoPtr->FAG.gaugeSensChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::ARGEncoderA,
					mechInfoPtr->ARG.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::ARGEncoderB,
					mechInfoPtr->ARG.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::ARGGaugeSensorA,
					mechInfoPtr->ARG.gaugeSensChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::ARGGaugeSensorB,
					mechInfoPtr->ARG.gaugeSensChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::MMRotEncoderA,
					mechInfoPtr->MMRot.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::MMRotEncoderB,
					mechInfoPtr->MMRot.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::TVMEncoderA,
					mechInfoPtr->TVM.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::TVMEncoderB,
					mechInfoPtr->TVM.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::TVMRotEncoderA,
					mechInfoPtr->TVMRot.encoderChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::TVMRotEncoderB,
					mechInfoPtr->TVMRot.encoderChB);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::LDMMMGaugeSensorA,
					mechInfoPtr->LDMMM.gaugeSensChA);
	saveSingleValue(localDatabaseInfo::tableName::signal,
					localDatabaseInfo::tableFieldName::signalDefValue,
					localDatabaseInfo::signalID::LDMMMGaugeSensorB,
					mechInfoPtr->LDMMM.gaugeSensChB);
	///\todo Добавить сохранение дискретных сигналов
}


void modelMP::makeAndTransmitPCS1Pack()
{
	//txEthPack.clear();

	txEthPack.CSGUSet.PSC1.header.MacSource[0] = infoCSGUPack.PSC1.MAC[0];
	txEthPack.CSGUSet.PSC1.header.MacSource[1] = infoCSGUPack.PSC1.MAC[1];
	txEthPack.CSGUSet.PSC1.header.MacSource[2] = infoCSGUPack.PSC1.MAC[2];
	txEthPack.CSGUSet.PSC1.header.MacSource[3] = infoCSGUPack.PSC1.MAC[3];
	txEthPack.CSGUSet.PSC1.header.MacSource[4] = infoCSGUPack.PSC1.MAC[4];
	txEthPack.CSGUSet.PSC1.header.MacSource[5] = infoCSGUPack.PSC1.MAC[5];

	txEthPack.CSGUSet.PSC1.header.MacDist[0] = infoCSGUPack.PSC1.MAC_MCS[0];
	txEthPack.CSGUSet.PSC1.header.MacDist[1] = infoCSGUPack.PSC1.MAC_MCS[1];
	txEthPack.CSGUSet.PSC1.header.MacDist[2] = infoCSGUPack.PSC1.MAC_MCS[2];
	txEthPack.CSGUSet.PSC1.header.MacDist[3] = infoCSGUPack.PSC1.MAC_MCS[3];
	txEthPack.CSGUSet.PSC1.header.MacDist[4] = infoCSGUPack.PSC1.MAC_MCS[4];
	txEthPack.CSGUSet.PSC1.header.MacDist[5] = infoCSGUPack.PSC1.MAC_MCS[5];

	txEthPack.CSGUSet.PSC1.header.DataLenght = PSC_TX_LENGTH - 2;
	txEthPack.CSGUSet.PSC1.header.DeviceID = 0x12;
	txEthPack.CSGUSet.PSC1.header.TypePack = 0x23;
	txEthPack.CSGUSet.PSC1.header.SessionId = infoCSGUPack.PSC1.sessionID;
	txEthPack.CSGUSet.PSC1.header.Mode = infoCSGUPack.PSC1.mode;
	txEthPack.CSGUSet.PSC1.header.SensorCount = infoCSGUPack.PSC1.sensorCount;

	for (uint8_t i = 0; i < PSC_SENSOR_COUNT; i++)
	{
		txEthPack.CSGUSet.PSC1.data.sensors.sens[i] = infoCSGUPack.PSC1.sensors.sens[i];
		txEthPack.CSGUSet.PSC1.errors.sensors.sens[i] = infoCSGUPack.PSC1.sensors.sens[i];

		for (uint8_t j = 0; j < 12; j++)
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[i].Sensor.byte[j] = 0;
			txEthPack.CSGUSet.PSC1.errors.sensors.sens[i].Sensor.byte[j] = 0;
		}
	}

	for (uint16_t t = 0; t < txEthPack.CSGUSet.PSC1.header.SensorCount; t++)
	{
		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CSGU) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::MDVV))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.mdvv.out_high_st = infoCSGUPack.PSC1.mdvvOutState.dataWord >> 8;
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.mdvv.out_low_st = infoCSGUPack.PSC1.mdvvOutState.dataWord;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encBridge))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->bridge.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encTrolley))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->trolley.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encFAG))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->FAG.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encARG))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->ARG.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encMMRot))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->MMRot.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encTVM))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->TVM.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::encTVMRot))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->TVMRot.encoderChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensFAG))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->FAG.gaugeSensChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensARG))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->ARG.gaugeSensChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensLDMMM))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->LDMMM.gaugeSensChARAW;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN1) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomPSC1.longData;
		}

		if ((txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.PSC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomRMChA.longData;
		}
	}

	TransmitProcessing(PSC_TX_LENGTH);
}

void modelMP::makeAndTransmitPCS2Pack()
{
	//txEthPack.clear();

	txEthPack.CSGUSet.PSC2.header.MacSource[0] = infoCSGUPack.PSC2.MAC[0];
	txEthPack.CSGUSet.PSC2.header.MacSource[1] = infoCSGUPack.PSC2.MAC[1];
	txEthPack.CSGUSet.PSC2.header.MacSource[2] = infoCSGUPack.PSC2.MAC[2];
	txEthPack.CSGUSet.PSC2.header.MacSource[3] = infoCSGUPack.PSC2.MAC[3];
	txEthPack.CSGUSet.PSC2.header.MacSource[4] = infoCSGUPack.PSC2.MAC[4];
	txEthPack.CSGUSet.PSC2.header.MacSource[5] = infoCSGUPack.PSC2.MAC[5];

	txEthPack.CSGUSet.PSC2.header.MacDist[0] = infoCSGUPack.PSC2.MAC_MCS[0];
	txEthPack.CSGUSet.PSC2.header.MacDist[1] = infoCSGUPack.PSC2.MAC_MCS[1];
	txEthPack.CSGUSet.PSC2.header.MacDist[2] = infoCSGUPack.PSC2.MAC_MCS[2];
	txEthPack.CSGUSet.PSC2.header.MacDist[3] = infoCSGUPack.PSC2.MAC_MCS[3];
	txEthPack.CSGUSet.PSC2.header.MacDist[4] = infoCSGUPack.PSC2.MAC_MCS[4];
	txEthPack.CSGUSet.PSC2.header.MacDist[5] = infoCSGUPack.PSC2.MAC_MCS[5];

	txEthPack.CSGUSet.PSC2.header.DataLenght = PSC_TX_LENGTH - 2;
	txEthPack.CSGUSet.PSC2.header.DeviceID = 0x12;
	txEthPack.CSGUSet.PSC2.header.TypePack = 0x23;
	txEthPack.CSGUSet.PSC2.header.SessionId = infoCSGUPack.PSC2.sessionID;
	txEthPack.CSGUSet.PSC2.header.Mode = infoCSGUPack.PSC2.mode;
	txEthPack.CSGUSet.PSC2.header.SensorCount = infoCSGUPack.PSC2.sensorCount;

	for (uint8_t i = 0; i < PSC_SENSOR_COUNT; i++)
	{
		txEthPack.CSGUSet.PSC2.data.sensors.sens[i] = infoCSGUPack.PSC2.sensors.sens[i];
		txEthPack.CSGUSet.PSC2.errors.sensors.sens[i] = infoCSGUPack.PSC2.sensors.sens[i];

		for (uint8_t j = 0; j < 12; j++)
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[i].Sensor.byte[j] = 0;
			txEthPack.CSGUSet.PSC2.errors.sensors.sens[i].Sensor.byte[j] = 0;
		}
	}

	for (uint16_t t = 0; t < txEthPack.CSGUSet.PSC2.header.SensorCount; t++)
	{
		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CSGU) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::MDVV))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.mdvv.out_high_st = infoCSGUPack.PSC2.mdvvOutState.dataWord >> 8;
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.mdvv.out_low_st = infoCSGUPack.PSC2.mdvvOutState.dataWord;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encBridge))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->bridge.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encTrolley))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->trolley.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encFAG))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->FAG.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encARG))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->ARG.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encMMRot))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->MMRot.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encTVM))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->TVM.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::encTVMRot))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.encoder.value = mechInfoPtr->TVMRot.encoderChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensFAG))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->FAG.gaugeSensChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensARG))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->ARG.gaugeSensChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::gaugeSensLDMMM))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.tenzo.value = mechInfoPtr->LDMMM.gaugeSensChBRAW;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN1) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomPSC2.longData;
		}

		if ((txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.PSC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomRMChB.longData;
		}
	}

	TransmitProcessing(PSC_TX_LENGTH);
}

void modelMP::makeAndTransmitDCC1Pack()
{
	//txEthPack.clear();

	txEthPack.CSGUSet.DCC1.header.MacSource[0] = infoCSGUPack.DCC1.MAC[0];
	txEthPack.CSGUSet.DCC1.header.MacSource[1] = infoCSGUPack.DCC1.MAC[1];
	txEthPack.CSGUSet.DCC1.header.MacSource[2] = infoCSGUPack.DCC1.MAC[2];
	txEthPack.CSGUSet.DCC1.header.MacSource[3] = infoCSGUPack.DCC1.MAC[3];
	txEthPack.CSGUSet.DCC1.header.MacSource[4] = infoCSGUPack.DCC1.MAC[4];
	txEthPack.CSGUSet.DCC1.header.MacSource[5] = infoCSGUPack.DCC1.MAC[5];

	txEthPack.CSGUSet.DCC1.header.MacDist[0] = infoCSGUPack.DCC1.MAC_MCS[0];
	txEthPack.CSGUSet.DCC1.header.MacDist[1] = infoCSGUPack.DCC1.MAC_MCS[1];
	txEthPack.CSGUSet.DCC1.header.MacDist[2] = infoCSGUPack.DCC1.MAC_MCS[2];
	txEthPack.CSGUSet.DCC1.header.MacDist[3] = infoCSGUPack.DCC1.MAC_MCS[3];
	txEthPack.CSGUSet.DCC1.header.MacDist[4] = infoCSGUPack.DCC1.MAC_MCS[4];
	txEthPack.CSGUSet.DCC1.header.MacDist[5] = infoCSGUPack.DCC1.MAC_MCS[5];

	txEthPack.CSGUSet.DCC1.header.DataLenght = DCC_TX_LENGTH - 2;
	txEthPack.CSGUSet.DCC1.header.DeviceID = 0x12;
	txEthPack.CSGUSet.DCC1.header.TypePack = 0x23;
	txEthPack.CSGUSet.DCC1.header.SessionId = infoCSGUPack.DCC1.sessionID;
	txEthPack.CSGUSet.DCC1.header.Mode = infoCSGUPack.DCC1.mode;
	txEthPack.CSGUSet.DCC1.header.SensorCount = infoCSGUPack.DCC1.sensorCount;

	for (uint8_t i = 0; i < DCC_SENSOR_COUNT; i++)
	{
		txEthPack.CSGUSet.DCC1.data.sensors.sens[i] = infoCSGUPack.DCC1.sensors.sens[i];
		txEthPack.CSGUSet.DCC1.errors.sensors.sens[i] = infoCSGUPack.DCC1.sensors.sens[i];

		for (uint8_t j = 0; j < 12; j++)
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[i].Sensor.byte[j] = 0;
			txEthPack.CSGUSet.DCC1.errors.sensors.sens[i].Sensor.byte[j] = 0;
		}
	}

	for (uint16_t t = 0; t < txEthPack.CSGUSet.DCC1.header.SensorCount; t++)
	{
		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::bridge))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->bridge.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->bridge.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::trolley))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->trolley.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->trolley.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::FAG))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->FAG.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->FAG.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::ARG))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->ARG.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->ARG.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::MMRot))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->MMRot.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->MMRot.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::TVM))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->TVM.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->TVM.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::TVMRot))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->TVMRot.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->TVMRot.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::LDMMM1))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.statusWord = mechInfoPtr->LDMMM.statusWord;
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.freq.freq = mechInfoPtr->LDMMM.frequency;
		}

		if ((txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN1) &&
			(txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.DCC1.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomDCC1.longData;
		}
	}

	TransmitProcessing(DCC_TX_LENGTH);
}

void modelMP::makeAndTransmitDCC2Pack()
{
	//txEthPack.clear();

	txEthPack.CSGUSet.DCC2.header.MacSource[0] = infoCSGUPack.DCC2.MAC[0];
	txEthPack.CSGUSet.DCC2.header.MacSource[1] = infoCSGUPack.DCC2.MAC[1];
	txEthPack.CSGUSet.DCC2.header.MacSource[2] = infoCSGUPack.DCC2.MAC[2];
	txEthPack.CSGUSet.DCC2.header.MacSource[3] = infoCSGUPack.DCC2.MAC[3];
	txEthPack.CSGUSet.DCC2.header.MacSource[4] = infoCSGUPack.DCC2.MAC[4];
	txEthPack.CSGUSet.DCC2.header.MacSource[5] = infoCSGUPack.DCC2.MAC[5];

	txEthPack.CSGUSet.DCC2.header.MacDist[0] = infoCSGUPack.DCC2.MAC_MCS[0];
	txEthPack.CSGUSet.DCC2.header.MacDist[1] = infoCSGUPack.DCC2.MAC_MCS[1];
	txEthPack.CSGUSet.DCC2.header.MacDist[2] = infoCSGUPack.DCC2.MAC_MCS[2];
	txEthPack.CSGUSet.DCC2.header.MacDist[3] = infoCSGUPack.DCC2.MAC_MCS[3];
	txEthPack.CSGUSet.DCC2.header.MacDist[4] = infoCSGUPack.DCC2.MAC_MCS[4];
	txEthPack.CSGUSet.DCC2.header.MacDist[5] = infoCSGUPack.DCC2.MAC_MCS[5];

	txEthPack.CSGUSet.DCC2.header.DataLenght = DCC_TX_LENGTH - 2;
	txEthPack.CSGUSet.DCC2.header.DeviceID = 0x12;
	txEthPack.CSGUSet.DCC2.header.TypePack = 0x23;
	txEthPack.CSGUSet.DCC2.header.SessionId = infoCSGUPack.DCC2.sessionID;
	txEthPack.CSGUSet.DCC2.header.Mode = infoCSGUPack.DCC2.mode;
	txEthPack.CSGUSet.DCC2.header.SensorCount = infoCSGUPack.DCC2.sensorCount;

	for (uint8_t i = 0; i < DCC_SENSOR_COUNT; i++)
	{
		txEthPack.CSGUSet.DCC2.data.sensors.sens[i] = infoCSGUPack.DCC2.sensors.sens[i];
		txEthPack.CSGUSet.DCC2.errors.sensors.sens[i] = infoCSGUPack.DCC2.sensors.sens[i];

		for (uint8_t j = 0; j < 12; j++)
		{
			txEthPack.CSGUSet.DCC2.data.sensors.sens[i].Sensor.byte[j] = 0;
			txEthPack.CSGUSet.DCC2.errors.sensors.sens[i].Sensor.byte[j] = 0;
		}
	}

	for (uint16_t t = 0; t < txEthPack.CSGUSet.DCC2.header.SensorCount; t++)
	{
		if ((txEthPack.CSGUSet.DCC2.data.sensors.sens[t].Interface == CSGU::sensorInterface::CAN1) &&
			(txEthPack.CSGUSet.DCC2.data.sensors.sens[t].Address == CSGU::sensorAddress::IRIOM))
		{
			txEthPack.CSGUSet.DCC2.data.sensors.sens[t].Sensor.DataFromSen.canopen.iriomIn.dataIn.longData = iriomData->iriomDCC2.longData;
		}
	}

	TransmitProcessing(DCC_TX_LENGTH);
}

void modelMP::procWeightOnMech()
{
	///\todo Переделать всё на QMap<unsigned int, double> где ключ = тип изделия, значение = масса
	/// Добавить повысотки и потерю веса при посадке на изделие
	double weightOnFAG = constants->weights.weightMM;
	double weightOnARG = constants->weights.weightARG;

	prodQuery->exec("SELECT items.type AS \"prodType\" "
					"FROM public.items "
					"WHERE items.xyid = -1");

	if (prodQuery->size() > 0)
	{
		while (prodQuery->next())
		{
			unsigned int type = prodQuery->value("prodType").toInt();

			switch (type)
			{
				case remoteDatabaseInfo::prodType::FA:
				{
					weightOnFAG += constants->weights.weightFA;
					break;
				}

				case remoteDatabaseInfo::prodType::Plug:
				{
					weightOnFAG += constants->weights.weightPlug;
					break;
				}

				case remoteDatabaseInfo::prodType::ClusterCase:
				{
					weightOnFAG += constants->weights.weightClusterCase;
					break;
				}

				case remoteDatabaseInfo::prodType::DeviceRetrDropFA:
				{
					weightOnFAG += constants->weights.weightRetrDropFA;
					break;
				}

				case remoteDatabaseInfo::prodType::DeviceFAInstLvlCtrl:
				{
					weightOnFAG += constants->weights.weightFAInstLevelCtrl;
					break;
				}

				case remoteDatabaseInfo::prodType::LTB:
				{
					weightOnFAG += constants->weights.weightLTB;
					break;
				}

				case remoteDatabaseInfo::prodType::FAImit:
				{
					weightOnFAG += constants->weights.weightFA;
					break;
				}

				default: break;
			}
		}
	}

	prodQuery->finish();

	prodQuery->exec("SELECT items.type AS \"prodType\" "
					"FROM public.items "
					"WHERE items.xyid = -2");

	if (prodQuery->size() > 0)
	{
		while (prodQuery->next())
		{
			unsigned int type = prodQuery->value("prodType").toInt();

			switch (type)
			{
				case remoteDatabaseInfo::prodType::Cluster:
				{
					weightOnARG += constants->weights.weightCluster;
				}

				default: break;
			}
		}
	}

	prodQuery->finish();

	double distBetweenFAGAndARG = mechInfoPtr->ARG.encoderChA - mechInfoPtr->FAG.encoderChA;
	if (distBetweenFAGAndARG > constants->distFixClosedState)
	{
		weightOnFAG += constants->weights.weightFixSteeringLoad;
	}
	else
	{
		weightOnARG += constants->weights.weightFixSteeringLoad;
	}

	if (!localEvent.noCouplingFAG && !localEvent.noUncouplingFAG)
	{
		if (localEvent.overWeightFAG)
		{
			FAG->setWeight((weightOnFAG + OVERWEIGHT_FAG) / 2, (weightOnFAG + OVERWEIGHT_FAG) / 2);
		}
		else if (localEvent.underWeightFAG)
		{
			FAG->setWeight((weightOnFAG - UNDERWEIGHT_FAG) / 2, (weightOnFAG - UNDERWEIGHT_FAG) / 2);
		}
		else
		{
			FAG->setWeight(weightOnFAG / 2, weightOnFAG / 2);
		}
	}

	if (!localEvent.noCouplingARG && !localEvent.noUncouplingARG)
	{
		if (localEvent.overWeightARG)
		{
			ARG->setWeight((weightOnARG + OVERWEIGHT_ARG) / 2, (weightOnARG + OVERWEIGHT_ARG) / 2);
		}
		else if (localEvent.underWeightARG)
		{
			ARG->setWeight((weightOnARG - UNDERWEIGHT_ARG) / 2, (weightOnARG - UNDERWEIGHT_ARG) / 2);
		}
		else
		{
			ARG->setWeight(weightOnARG / 2, weightOnARG / 2);
		}
	}
}

void modelMP::procDiscSignals()
{
	static QList<discSignalStatusStruct> tmpList;
	uint64_t tmpLong = 1;
	tmpList.clear();
	iriomData->clear();

	tmpList.append(mechInfoPtr->bridge.discretSignals);
	tmpList.append(mechInfoPtr->trolley.discretSignals);
	tmpList.append(mechInfoPtr->FAG.discretSignals);
	tmpList.append(mechInfoPtr->ARG.discretSignals);
	tmpList.append(mechInfoPtr->MMRot.discretSignals);
	tmpList.append(mechInfoPtr->TVM.discretSignals);
	tmpList.append(mechInfoPtr->TVMRot.discretSignals);
	tmpList.append(mechInfoPtr->LDMMM.discretSignals);
	tmpList.append(mechInfoPtr->discSignals.discretSignals);

	foreach (discSignalStatusStruct sigStatus, tmpList)
	{
		if (sigStatus.state)
		{
			switch (sigStatus.tDevice)
			{
				case localDatabaseInfo::signalTypeDevice::iriomPSC1:
				{
					iriomData->iriomPSC1.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				case localDatabaseInfo::signalTypeDevice::iriomPSC2:
				{
					iriomData->iriomPSC2.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				case localDatabaseInfo::signalTypeDevice::iriomDCC1:
				{
					iriomData->iriomDCC1.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				case localDatabaseInfo::signalTypeDevice::iriomDCC2:
				{
					iriomData->iriomDCC2.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				case localDatabaseInfo::signalTypeDevice::iriomRMChA:
				{
					iriomData->iriomRMChA.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				case localDatabaseInfo::signalTypeDevice::iriomRMChB:
				{
					iriomData->iriomRMChB.longData ^= tmpLong << (sigStatus.numPin - 1);
					break;
				}

				default: break;
			}
		}
	}
}

void modelMP::procMDVV()
{
	if (mdvvPSC1.dataWord != infoCSGUPack.PSC1.mdvvOutState.dataWord)
	{
		if (mdvvPSC1.PSC1.siren != infoCSGUPack.PSC1.mdvvOutState.PSC1.siren)
		{
			icpconOutState.fld.siren = infoCSGUPack.PSC1.mdvvOutState.PSC1.siren ? 1 : 0;
		}

		mdvvPSC1.dataWord = infoCSGUPack.PSC1.mdvvOutState.dataWord;
	}

	if (mdvvPSC2.dataWord != infoCSGUPack.PSC2.mdvvOutState.dataWord)
	{
		if (mdvvPSC2.PSC2.extBrakeFAG != infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeFAG)
		{
			if (infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeFAG)
			{
				QTimer::singleShot(constants->extBrakeRemDelayFAG, this, SLOT(pullFAGExtBrakeUp()));
			}
			else
			{
				QTimer::singleShot(constants->extBrakeApplDelayFAG, this, SLOT(pushFAGExtBrakeDown()));
			}
		}

		if (mdvvPSC2.PSC2.extBrakeARG != infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeARG)
		{
			if (infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeARG)
			{
				QTimer::singleShot(constants->extBrakeRemDelayARG, this, SLOT(pullARGExtBrakeUp()));
			}
			else
			{
				QTimer::singleShot(constants->extBrakeApplDelayARG, this, SLOT(pushARGExtBrakeDown()));
			}
		}

		if (mdvvPSC2.PSC2.extBrakeTVM != infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeTVM)
		{
			if (infoCSGUPack.PSC2.mdvvOutState.PSC2.extBrakeTVM)
			{
				QTimer::singleShot(constants->extBrakeRemDelayTVM, this, SLOT(pullTVMExtBrakeUp()));
			}
			else
			{
				QTimer::singleShot(constants->extBrakeApplDelayTVM, this, SLOT(pushTVMExtBrakeDown()));
			}
		}

		mdvvPSC2.dataWord = infoCSGUPack.PSC2.mdvvOutState.dataWord;
	}
}

void modelMP::loadSettings()
{
	loadSignals();
	loadConstants();
	loadSensorsData();
	bridge->updateConstants(mechConst);
	trolley->updateConstants(mechConst);
	FAG->updateConstants(mechConst);
	ARG->updateConstants(mechConst);
	MMRot->updateConstants(mechConst);
	TVM->updateConstants(mechConst);
	TVMRot->updateConstants(mechConst);
}

void modelMP::loadConstants()
{
	constants->extBrakeRemDelayFAG						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeRemoveFAG).toDouble();
	constants->extBrakeApplDelayFAG						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeApplyFAG).toDouble();
	constants->extBrakeRemDelayARG						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeRemoveARG).toDouble();
	constants->extBrakeApplDelayARG						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeApplyARG).toDouble();
	constants->extBrakeRemDelayTVM						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeRemoveTVM).toDouble();
	constants->extBrakeApplDelayTVM						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::delayExtBrakeApplyTVM).toDouble();
	constants->weights.weightClusterCase				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightClusterCase).toDouble();
	constants->weights.weightCluster					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightCluster).toDouble();
	constants->weights.weightFA							= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightFA).toDouble();
	constants->weights.weightLTB						= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightLTB).toDouble();
	constants->weights.weightFAInstLevelCtrl			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightFAInstLevelCtrl).toDouble();
	constants->weights.weightRetrDropFA					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightRetrDropFA).toDouble();
	constants->weights.weightPlug						= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightPlug).toDouble();
	constants->weights.weightMM							= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightMM).toDouble();
	constants->weights.weightARG						= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightARG).toDouble();
	constants->weights.weightFixSteeringLoad			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::weightFixSteeringLoad).toDouble();
	constants->distFixClosedState						= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::distForFixClosed).toDouble();

	mechConst->bridgeConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::bridgeAcceleration).toDouble();
	mechConst->bridgeConstants.accelerationCoefficient	= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->bridgeConstants.reverseMovement			= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementBridge).toUInt();
	mechConst->bridgeConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::bridgeSpdToFreqCoeff).toDouble();
	mechConst->bridgeConstants.encACoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::bridgeEncoderA).toDouble();
	mechConst->bridgeConstants.encACoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::bridgeEncoderA).toDouble();
	mechConst->bridgeConstants.encBCoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::bridgeEncoderB).toDouble();
	mechConst->bridgeConstants.encBCoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::bridgeEncoderB).toDouble();

	mechConst->trolleyConstants.acceleration			= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::trolleyAcceleration).toDouble();
	mechConst->trolleyConstants.accelerationCoefficient	= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->trolleyConstants.reverseMovement			= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementTrolley).toUInt();
	mechConst->trolleyConstants.spdToFreqCoefficient	= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::trolleySpdToFreqCoeff).toDouble();
	mechConst->trolleyConstants.encACoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::trolleyEncoderA).toDouble();
	mechConst->trolleyConstants.encACoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::trolleyEncoderA).toDouble();
	mechConst->trolleyConstants.encBCoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::trolleyEncoderB).toDouble();
	mechConst->trolleyConstants.encBCoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::trolleyEncoderB).toDouble();

	mechConst->FAGConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::FAGAcceleration).toDouble();
	mechConst->FAGConstants.accelerationCoefficient		= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->FAGConstants.reverseMovement				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementFAG).toUInt();
	mechConst->FAGConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::FAGSpdToFreqCoeff).toDouble();
	mechConst->FAGConstants.encACoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::FAGEncoderA).toDouble();
	mechConst->FAGConstants.encACoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::FAGEncoderA).toDouble();
	mechConst->FAGConstants.encBCoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::FAGEncoderB).toDouble();
	mechConst->FAGConstants.encBCoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::FAGEncoderB).toDouble();
	mechConst->FAGConstants.gaugeSensACoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::FAGGaugeSensorA).toDouble();
	mechConst->FAGConstants.gaugeSensACoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::FAGGaugeSensorA).toDouble();
	mechConst->FAGConstants.gaugeSensBCoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::FAGGaugeSensorB).toDouble();
	mechConst->FAGConstants.gaugeSensBCoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::FAGGaugeSensorB).toDouble();

	mechConst->ARGConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::ARGAcceleration).toDouble();
	mechConst->ARGConstants.accelerationCoefficient		= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->ARGConstants.reverseMovement				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementARG).toUInt();
	mechConst->ARGConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::ARGSpdToFreqCoeff).toDouble();
	mechConst->ARGConstants.encACoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::ARGEncoderA).toDouble();
	mechConst->ARGConstants.encACoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::ARGEncoderA).toDouble();
	mechConst->ARGConstants.encBCoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::ARGEncoderB).toDouble();
	mechConst->ARGConstants.encBCoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::ARGEncoderB).toDouble();
	mechConst->ARGConstants.gaugeSensACoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::ARGGaugeSensorA).toDouble();
	mechConst->ARGConstants.gaugeSensACoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::ARGGaugeSensorA).toDouble();
	mechConst->ARGConstants.gaugeSensBCoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::ARGGaugeSensorB).toDouble();
	mechConst->ARGConstants.gaugeSensBCoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::ARGGaugeSensorB).toDouble();

	mechConst->MMRotConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::MMRotAcceleration).toDouble();
	mechConst->MMRotConstants.accelerationCoefficient	= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->MMRotConstants.reverseMovement			= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementMMRot).toUInt();
	mechConst->MMRotConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::MMRotSpdToFreqCoeff).toDouble();
	mechConst->MMRotConstants.encACoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::MMRotEncoderA).toDouble();
	mechConst->MMRotConstants.encACoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::MMRotEncoderA).toDouble();
	mechConst->MMRotConstants.encBCoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::MMRotEncoderB).toDouble();
	mechConst->MMRotConstants.encBCoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::MMRotEncoderB).toDouble();

	mechConst->TVMConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::TVMAcceleration).toDouble();
	mechConst->TVMConstants.accelerationCoefficient		= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->TVMConstants.reverseMovement				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementTVM).toUInt();
	mechConst->TVMConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::TVMSpdToFreqCoeff).toDouble();
	mechConst->TVMConstants.encACoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::TVMEncoderA).toDouble();
	mechConst->TVMConstants.encACoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::TVMEncoderA).toDouble();
	mechConst->TVMConstants.encBCoeffB					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::TVMEncoderB).toDouble();
	mechConst->TVMConstants.encBCoeffC					= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::TVMEncoderB).toDouble();

	mechConst->TVMRotConstants.acceleration				= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::TVMRotAcceleration).toDouble();
	mechConst->TVMRotConstants.accelerationCoefficient	= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::accelerationConverCoef).toDouble();
	mechConst->TVMRotConstants.reverseMovement			= getSingleValueLocalDB(localDatabaseInfo::tableName::constant,
																				localDatabaseInfo::tableFieldName::constantValue,
																				localDatabaseInfo::constantID::reverseMovementTVMRot).toUInt();
	mechConst->TVMRotConstants.spdToFreqCoefficient		= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::constant,
																				 remoteDatabaseInfo::tableFieldName::constantVal,
																				 remoteDatabaseInfo::constantID::TVMRotSpdToFreqCoeff).toDouble();
	mechConst->TVMRotConstants.encACoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::TVMRotEncoderA).toDouble();
	mechConst->TVMRotConstants.encACoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::TVMRotEncoderA).toDouble();
	mechConst->TVMRotConstants.encBCoeffB				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::TVMRotEncoderB).toDouble();
	mechConst->TVMRotConstants.encBCoeffC				= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::TVMRotEncoderB).toDouble();

	mechConst->LDMMMConstants.gaugeSensACoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::LDMMMGaugeSensorA).toDouble();
	mechConst->LDMMMConstants.gaugeSensACoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::LDMMMGaugeSensorA).toDouble();
	mechConst->LDMMMConstants.gaugeSensBCoeffB			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffB,
																				 remoteDatabaseInfo::signalID::LDMMMGaugeSensorB).toDouble();
	mechConst->LDMMMConstants.gaugeSensBCoeffC			= getSingleValueRemoteDB(remoteDatabaseInfo::tableName::signal,
																				 remoteDatabaseInfo::tableFieldName::signalCoeffC,
																				 remoteDatabaseInfo::signalID::LDMMMGaugeSensorB).toDouble();
}

void modelMP::loadSignals()
{
	discSignalSettTemplate *singleDiscSignalParam = new discSignalSettTemplate;

	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeDriveCB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeIntBrakeCB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeFanCB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeDriveFault));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis2ChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis2ChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis4ChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis4ChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeIntBrakeDisengagedChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeIntBrakeDisengagedRM));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeManualModeSwitchChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeManualModeSwitchChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB1CB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB2CB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB3CB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB4CB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB1NOChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB1NCChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB1NOChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB1NCChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB2NOChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB2NCChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB2NOChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB2NCChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB3NOChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB3NCChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB3NOChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB3NCChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB4NOChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB4NCChA));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB4NOChB));
	bridge->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake1YB4NCChB));

	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyDriveCB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyIntBrakeCB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyFanCB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyDriveFault));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis1ChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis1ChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis3ChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::limitSwitchAxis3ChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyIntBrakeDisengagedChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyIntBrakeDisengagedRM));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyManualModeSwitchChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyManualModeSwitchChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyOnCorridorAxis1ChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyOnCorridorAxis2ChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyOnCorridorAxis1ChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyOnCorridorAxis2ChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB1CB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB2CB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB3CB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB4CB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB1NOChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB1NCChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB1NOChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB1NCChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB2NOChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB2NCChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB2NOChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB2NCChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB3NOChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB3NCChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB3NOChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB3NCChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB4NOChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB4NCChA));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB4NOChB));
	trolley->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::seismicBrake2YB4NCChB));

	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGDriveCB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGIntBrakeCB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGFanCB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGDriveFault));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGIntBrakeDisengagedChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGIntBrakeDisengagedChB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGIntBrakeDisengagedRM));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGExtBrakeDisengagedChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGExtBrakeDisengagedChB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGExtBrakeDisengagedRM));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGManualModeSwitchChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGManualModeSwitchChB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGTopPositionChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGTopPositionChB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGTransportPositionChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGTransportPositionChB));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGMinimalSpeedZoneChA));
	FAG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FAGMinimalSpeedZoneChB));

	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGDriveCB));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGIntBrakeCB));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGFanCB));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGDriveFault));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGIntBrakeDisengaged));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGExtBrakeDisengagedChA));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGExtBrakeDisengagedChB));
	ARG->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::ARGExtBrakeDisengagedRM));

	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotDriveCB));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotIntBrakeCB));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotDriveFault));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngle0ChA));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngleMore50ChA));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngleLess50ChA));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngle0ChB));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngleMore50ChB));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotAngleLess50ChB));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotIntBrakeDisengaged));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotManualModeSwitchChA));
	MMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::MMRotManualModeSwitchChB));

	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMDriveCB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMIntBrakeCB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMFanCB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMDriveFault));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMTopPositionChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMTopPositionChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMTransportPositionChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMTransportPositionChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRopeSlackChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRopeSlackChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRopeTensionChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRopeTensionChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMCableSlackChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMCableSlackChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMIntBrakeDisengaged));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMExtBrakeDisengagedChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMExtBrakeDisengagedChB));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMExtBrakeDisengagedRM));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMManualModeSwitchChA));
	TVM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMManualModeSwitchChB));

	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotDriveCB));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotIntBrakeCB));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotDriveFault));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotAngleLess0ChA));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotAngleLess0ChB));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotAngleMore315ChA));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotAngleMore315ChB));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotIntBrakeDisengaged));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotManualModeSwitchChA));
	TVMRot->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::TVMRotManualModeSwitchChB));

	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1DriveCB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2DriveCB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1IntBrakeCB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2IntBrakeCB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1IntBrakeDisengaged));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2IntBrakeDisengaged));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1TopPositionChA));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1BottomPositionChA));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2TopPositionChA));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2BottomPositionChA));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1TopPositionChB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM1BottomPositionChB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2TopPositionChB));
	LDMMM->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::LDMMM2BottomPositionChB));

	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::DCC1CabinetClosed));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::DCC2CabinetClosed));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CabinetClosed));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CabinetClosed));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::DCC1IRIOMInPowerCtrl));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::DCC2IRIOMInPowerCtrl));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1IRIOMInPowerCtrl));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2IRIOMInPowerCtrl));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerRCCA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerRCCB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerEC));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerIMSS));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerSTS));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerTVMS));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerQF10));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerQF10));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerQF11));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerQF11));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerUPS));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerUPS));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerPLCRM));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerPLCRM));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV1));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV2));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV3));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV4));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV5));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1CircBreakerGV6));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV1));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV2));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV3));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV4));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV5));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2CircBreakerGV6));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1VoltCtrlIntBrakes));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2VoltCtrlExtBrakes));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1VoltCtrlPLC));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2VoltCtrlPLC));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1VoltCtrlDiscSens));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2VoltCtrlDiscSens));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC1VoltCtrlRelSys));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::PSC2VoltCtrlRelSys));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRCCAChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRCCAChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRCCBChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRCCBChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopPCCChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopPCCChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRMCabinetsChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::EmergStopRMCabinetsChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::CANRepeaterFaultChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::CANRepeaterFaultChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::pwrFaultOfSensorsChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::pwrFaultOfSensorsChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::RMCabinetsAreClosedChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::RMCabinetsAreClosedChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeCabinetIsClosedChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::bridgeCabinetIsClosedChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyCabinetIsClosedChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::trolleyCabinetIsClosedChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::StopFromSKNPChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::StopFromSKNPChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SeismicFromSIAZChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SeismicFromSIAZChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FireFromSAPPZChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FireFromSAPPZChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::StopFromPSC1));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::StopFromPSC2));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SeismicFromPSC1));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SeismicFromPSC2));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FireFromPSC1));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::FireFromPSC2));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::CrushFromCASChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::CrushFromCASChB));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SelfDiagnosisCASChA));
	otherDiscSignals->setDiscSigSett(loadSingleSignalSett(singleDiscSignalParam,localDatabaseInfo::signalID::SelfDiagnosisCASChB));

	delete singleDiscSignalParam;
}

void modelMP::loadSensorsData()
{
	mechConst->bridgeConstants.encAPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::bridgeEncoderA).toDouble();
	mechConst->bridgeConstants.encBPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::bridgeEncoderB).toDouble();
	mechConst->trolleyConstants.encAPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::trolleyEncoderA).toDouble();
	mechConst->trolleyConstants.encBPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::trolleyEncoderB).toDouble();
	mechConst->FAGConstants.encAPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::FAGEncoderA).toDouble();
	mechConst->FAGConstants.encBPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::FAGEncoderB).toDouble();
	mechConst->FAGConstants.gaugeSensAWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::FAGGaugeSensorA).toDouble();
	mechConst->FAGConstants.gaugeSensBWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::FAGGaugeSensorB).toDouble();
	mechConst->ARGConstants.encAPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::ARGEncoderA).toDouble();
	mechConst->ARGConstants.encBPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::ARGEncoderB).toDouble();
	mechConst->ARGConstants.gaugeSensAWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::ARGGaugeSensorB).toDouble();
	mechConst->ARGConstants.gaugeSensBWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::ARGGaugeSensorB).toDouble();
	mechConst->MMRotConstants.encAPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::MMRotEncoderA).toDouble();
	mechConst->MMRotConstants.encBPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::MMRotEncoderB).toDouble();
	mechConst->TVMConstants.encAPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::TVMEncoderA).toDouble();
	mechConst->TVMConstants.encBPos					= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::TVMEncoderB).toDouble();
	mechConst->TVMRotConstants.encAPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::TVMRotEncoderA).toDouble();
	mechConst->TVMRotConstants.encBPos				= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::TVMRotEncoderB).toDouble();
	mechConst->LDMMMConstants.gaugeSensAWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::LDMMMGaugeSensorB).toDouble();
	mechConst->LDMMMConstants.gaugeSensBWeight		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
																			localDatabaseInfo::tableFieldName::signalDefValue,
																			localDatabaseInfo::signalID::LDMMMGaugeSensorB).toDouble();
}

QVariant modelMP::getSingleValueLocalDB(QString tableName, QString fieldName, unsigned int ID)
{
	QVariant result;
	QString execStr = "SELECT $1.$2 AS \"value\" "
					  "FROM public.$1 "
					  "WHERE $1.id = $3";

	execStr.replace("$1", tableName);
	execStr.replace("$2", fieldName);
	execStr.replace("$3", QVariant(ID).toString());

	localQuery->exec(execStr);
	localQuery->first();
	result = localQuery->value("value");
	localQuery->finish();
	return result;
}

QVariant modelMP::getSingleValueRemoteDB(QString tableName, QString fieldName, unsigned int ID)
{
	QVariant result;
	QString execStr = "SELECT $1.$2 AS \"value\" "
					  "FROM public.$1 "
					  "WHERE $1.id = $3";

	execStr.replace("$1", tableName);
	execStr.replace("$2", fieldName);
	execStr.replace("$3", QVariant(ID).toString());

	remoteQuery->exec(execStr);
	remoteQuery->first();
	result = remoteQuery->value("value");
	remoteQuery->finish();
	return result;
}

void modelMP::saveSingleValue(QString tableName, QString fieldName, unsigned int ID, double value)
{
	QString execStr = "UPDATE $1 "
					  "SET $2=$4 "
					  "WHERE id = $3";

	execStr.replace("$1", tableName);
	execStr.replace("$2", fieldName);
	execStr.replace("$3", QVariant(ID).toString());
	execStr.replace("$4", QVariant(value).toString());
	localQuery->exec(execStr);
	localQuery->finish();
}

discSignalSettTemplate* modelMP::loadSingleSignalSett(discSignalSettTemplate *sigStr, unsigned int sigID)
{
	sigStr->clear();
	sigStr->sigID = sigID;
	sigStr->nameRus		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalNameRus,
												sigID).toString();
	sigStr->nameEng		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalNameEng,
												sigID).toString();
	sigStr->emulate		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalEmulate,
												sigID).toBool();
	sigStr->state		= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalDefValue,
												sigID).toInt();
	sigStr->typeDevice	= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalTypeDevice,
												sigID).toInt();
	sigStr->numberPin	= getSingleValueLocalDB(localDatabaseInfo::tableName::signal,
												localDatabaseInfo::tableFieldName::signalNumPin,
												sigID).toInt();

	return sigStr;
}

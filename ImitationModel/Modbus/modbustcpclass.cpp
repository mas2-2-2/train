#include "modbustcpclass.h"

ModbusTCPClass::ModbusTCPClass(QObject *parent)
	: QObject(parent)
{
	client = new QModbusTcpClient(this);

	inputsState = 0;
	outputsState = 0;
	selfState = QModbusClient::State::UnconnectedState;

	QString settPath(QDir::currentPath() + QDir::separator() + QString("config") + QDir::separator() + QString("settings.ini"));
	QSettings devSett(settPath, QSettings::IniFormat);

	devSett.beginGroup("ModbusICPCON");
	deviceNum = devSett.value("devNum", 0).toUInt();

	client->setConnectionParameter(QModbusDevice::NetworkAddressParameter, devSett.value("connIP").toString());
	client->setConnectionParameter(QModbusDevice::NetworkPortParameter, devSett.value("connPort").toUInt());
	client->setTimeout(300);
	client->setNumberOfRetries(3);
	client->connectDevice();

	connect(client, SIGNAL(stateChanged(QModbusDevice::State)), this, SLOT(onStateChanged(QModbusDevice::State)));
}

ModbusTCPClass::~ModbusTCPClass()
{
	client->disconnectDevice();
	delete client;
}

void ModbusTCPClass::workCycle()
{
	static unsigned int cnt = 0;

	cnt++;
	if (selfState == QModbusClient::State::ConnectedState)
	{
		if (cnt == 5) sendReadRequest();
		if (cnt == 10) setOutputs(outputsState);
	}
	else
	{
		if (cnt == 5 || cnt == 10) client->connectDevice();
	}

	if (cnt == 10) cnt = 0;
}

void ModbusTCPClass::sendReadRequest()
{
	if (!client) return;
	if (selfState != QModbusClient::State::ConnectedState) return;

	if (auto *rep = client->sendReadRequest(QModbusDataUnit(QModbusDataUnit::RegisterType::DiscreteInputs, 0, 6), 1))
	{
		if (!rep->isFinished())
		{
			connect(rep, SIGNAL(finished()), this, SLOT(procInputsResult()));
		}
		else
		{
			delete rep;
		}
	}
	else
	{
		qDebug() << "Modbus read error: " <<  client->errorString();
	}
}

void ModbusTCPClass::procInputsResult()
{
	QModbusReply *rep = qobject_cast<QModbusReply *>(sender());

	if (!rep) return;

	if (rep->error() == QModbusDevice::NoError)
	{
		const QModbusDataUnit unit = rep->result();
		uint8_t result = 0;

		for (uint i = 0; i < unit.valueCount(); i++)
		{
			result |= unit.value(i) << i;
		}

		inputsState = result;
	}
	else if (rep->error() == QModbusDevice::ProtocolError)
	{
		qDebug() << "Modbus result read error (protocol error)";
	}
	else
	{
		qDebug() << "Modbus result read error (unknown error)";
	}
	rep->deleteLater();
}

void ModbusTCPClass::procOutputsResult()
{
	QModbusReply *rep = qobject_cast<QModbusReply *>(sender());

	if (rep->error() == QModbusDevice::ProtocolError)
	{
		qDebug() << "Modbus result write error (protocol error)";
	}
	else if (rep->error() != QModbusDevice::NoError)
	{
		qDebug() << "Modbus result write error (unknown error)";
	}

	rep->deleteLater();
}

void ModbusTCPClass::setOutputs(uint8_t outs)
{
	if (!client) return;
	if (selfState != QModbusClient::State::ConnectedState) return;

	QModbusDataUnit writeUnit = QModbusDataUnit(QModbusDataUnit::Coils, 0, 6);

	for (int i = 0; i < 6; i++)
	{
		writeUnit.setValue(i, (outs & 1 << i) ? 1 : 0);
	}

	if (auto *reply = client->sendWriteRequest(writeUnit, 1))
	{
		if (!reply->isFinished())
		{
			connect(reply, SIGNAL(finished()), this, SLOT(procOutputsResult()));
		}
		else
		{
			reply->deleteLater();
		}
	}
	else
	{
		qDebug() << "Modbus write error: " + client->errorString();
	}
}

void ModbusTCPClass::onStateChanged(QModbusDevice::State state)
{
	selfState = state;

	emit updState(selfState);
}

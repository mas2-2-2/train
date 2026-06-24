#ifndef MODBUSTCPCLASS_H
#define MODBUSTCPCLASS_H

#include <QModbusTcpClient>
#include <QSettings>
#include <QDir>
#include <QDebug>
#include <cstdint>

class ModbusTCPClass : public QObject
{
	Q_OBJECT

	public:
		explicit ModbusTCPClass(QObject *parent = nullptr);
		~ModbusTCPClass();

		uint8_t getInputsState() { return inputsState; }
		QModbusDevice::State getConnectionState() { return selfState; }
		void setOutputsState(uint8_t outs) { outputsState = outs; }

	private:
		QModbusTcpClient *client;
		QModbusDevice::State selfState;

		unsigned int deviceNum;
		uint8_t inputsState;
		uint8_t outputsState;

		void sendReadRequest();
		void setOutputs(uint8_t outs);

	signals:
		void updState(QModbusDevice::State st);

	public slots:
		void workCycle();

	private slots:
		void procInputsResult();
		void procOutputsResult();
		void onStateChanged(QModbusDevice::State state);
};

#endif // MODBUSTCPCLASS_H

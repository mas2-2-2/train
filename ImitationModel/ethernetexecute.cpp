#include "ethernetexecute.h"

pcap_t *handle;
pcap_pkthdr* header = new pcap_pkthdr;
const unsigned char* pPacket;

bool isBFUSconnect = false;
bool testOut = false;
int packet;

TFromBfusPack txEthPack;
TToBfusPack rxEthPack;
infoCSGU infoCSGUPack;
std::mutex txSectionLock;

void initEthernet()
{
	std::thread threadBFUS(CSGUEthernetInit);
	threadBFUS.detach();
}

bool CSGUEthernetInit()
{
	char errbuf[PCAP_ERRBUF_SIZE];
	bpf_u_int32 mask;  /* Сетевая маска устройства */
	bpf_u_int32 net;

	pcap_if_t *alldevs, *d, *help;
	bool isOpenConnection = false;

	QString settPath(QDir::currentPath() + QDir::separator() + QString("config") + QDir::separator() + QString("settings.ini"));
	QSettings settCSGU(settPath, QSettings::IniFormat);
	int numberAdapterCSGU = settCSGU.value("EthConnection/MCSPortNum", -1).toInt();
	for (uint8_t i = 0; i < 6; i++)
	{
		infoCSGUPack.PSC1.MAC[i] = settCSGU.value("MAC_PSC1/MAC" + QVariant(i).toString()).toInt();
		infoCSGUPack.PSC2.MAC[i] = settCSGU.value("MAC_PSC2/MAC" + QVariant(i).toString()).toInt();
		infoCSGUPack.DCC1.MAC[i] = settCSGU.value("MAC_DCC1/MAC" + QVariant(i).toString()).toInt();
		infoCSGUPack.DCC2.MAC[i] = settCSGU.value("MAC_DCC2/MAC" + QVariant(i).toString()).toInt();
	}

	if (pcap_findalldevs(&alldevs, errbuf) == -1)
	{
		qDebug() << "No adapter";
	}
	else
	{
		int numbAdapter = 0;
		for(help=alldevs;help;help=help->next)
		{
			if(numbAdapter == numberAdapterCSGU)
				d = help;
			numbAdapter++;
		}
	}

	if (pcap_lookupnet(d->name, &net, &mask, errbuf) == -1)
	{
		net = 0;
		mask = 0;
		qDebug() << "Mask error";
	}

	qDebug() << "BFUS connect on adapter " << d->name;

	memset(errbuf, 0, PCAP_ERRBUF_SIZE);
	handle = pcap_open_live(d->name, 65536, 1, 1, errbuf);

	if (handle == NULL)
	{
		qDebug() << "BFUS not start";
	}
	else
	{
		qDebug() << "Start BFUS connection";

		isOpenConnection = true;
		isBFUSconnect = true;
		BFUSethernetProcessing();
	}

	return isOpenConnection;
}

void BFUSethernetProcessing()
{
	int numCSGU = 0;
	//qDebug() << "BFUS Ethernet";
	while(!testOut)
	{
		//qDebug() << "BFUS Ethernet";

		if ((packet = pcap_next_ex(handle, &header, &pPacket))> 0 /*&& header->caplen == 89*/)
		{
			//qDebug() << "Recieve BFUS packet. Size = " << header->caplen;
			memcpy(rxEthPack.byte, pPacket, header->caplen);
			numCSGU = checkCSGU();
			switch (numCSGU)
			{
				case (CSGU::typeCSGU::Void):
				{
					break;
				}

				case (CSGU::typeCSGU::PSC1):
				{
					if ((rxEthPack.CSGUSet.PSC1.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.PSC1.header.TypePack == 0x01))
					{
						infoCSGUPack.PSC1.MAC_MCS[0]	= rxEthPack.CSGUSet.PSC1.header.MacSource[0];
						infoCSGUPack.PSC1.MAC_MCS[1]	= rxEthPack.CSGUSet.PSC1.header.MacSource[1];
						infoCSGUPack.PSC1.MAC_MCS[2]	= rxEthPack.CSGUSet.PSC1.header.MacSource[2];
						infoCSGUPack.PSC1.MAC_MCS[3]	= rxEthPack.CSGUSet.PSC1.header.MacSource[3];
						infoCSGUPack.PSC1.MAC_MCS[4]	= rxEthPack.CSGUSet.PSC1.header.MacSource[4];
						infoCSGUPack.PSC1.MAC_MCS[5]	= rxEthPack.CSGUSet.PSC1.header.MacSource[5];
						infoCSGUPack.PSC1.sessionID		= rxEthPack.CSGUSet.PSC1.header.SessionId;
						infoCSGUPack.PSC1.mode			= rxEthPack.CSGUSet.PSC1.header.Mode;
						infoCSGUPack.PSC1.sensorCount	= rxEthPack.CSGUSet.PSC1.header.SensorCount;

						for (uint8_t j = 0; j < rxEthPack.CSGUSet.PSC1.header.SensorCount; j++)
						{
							infoCSGUPack.PSC1.sensors.sens[j] = rxEthPack.CSGUSet.PSC1.sensors.sens[j];
						}
					}

					if ((rxEthPack.CSGUSet.PSC1.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.PSC1.header.TypePack == 0x02))
					{
						for (uint16_t t = 0; t < rxEthPack.CSGUSet.PSC1.header.SensorCount; t++)
						{
							if ((rxEthPack.CSGUSet.PSC1.sensors.sens[t].Interface == CSGU::sensorInterface::CSGU) &&
								(rxEthPack.CSGUSet.PSC1.sensors.sens[t].Address == CSGU::sensorAddress::MDVV))
							{
								infoCSGUPack.PSC1.mdvvOutState.dataWord = rxEthPack.CSGUSet.PSC1.sensors.singleSensor.mdvv.Sensor.DataToSen.mdvv.out;
							}

						}
					}

					break;
				}

				case (CSGU::typeCSGU::PSC2):
				{
					if ((rxEthPack.CSGUSet.PSC2.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.PSC2.header.TypePack == 0x01))
					{
						infoCSGUPack.PSC2.MAC_MCS[0]	= rxEthPack.CSGUSet.PSC2.header.MacSource[0];
						infoCSGUPack.PSC2.MAC_MCS[1]	= rxEthPack.CSGUSet.PSC2.header.MacSource[1];
						infoCSGUPack.PSC2.MAC_MCS[2]	= rxEthPack.CSGUSet.PSC2.header.MacSource[2];
						infoCSGUPack.PSC2.MAC_MCS[3]	= rxEthPack.CSGUSet.PSC2.header.MacSource[3];
						infoCSGUPack.PSC2.MAC_MCS[4]	= rxEthPack.CSGUSet.PSC2.header.MacSource[4];
						infoCSGUPack.PSC2.MAC_MCS[5]	= rxEthPack.CSGUSet.PSC2.header.MacSource[5];
						infoCSGUPack.PSC2.sessionID		= rxEthPack.CSGUSet.PSC2.header.SessionId;
						infoCSGUPack.PSC2.mode			= rxEthPack.CSGUSet.PSC2.header.Mode;
						infoCSGUPack.PSC2.sensorCount	= rxEthPack.CSGUSet.PSC2.header.SensorCount;

						for (uint8_t j = 0; j < rxEthPack.CSGUSet.PSC2.header.SensorCount; j++)
						{
							infoCSGUPack.PSC2.sensors.sens[j] = rxEthPack.CSGUSet.PSC2.sensors.sens[j];
						}
					}

					if ((rxEthPack.CSGUSet.PSC2.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.PSC2.header.TypePack == 0x02))
					{
						for (uint16_t t = 0; t < rxEthPack.CSGUSet.PSC2.header.SensorCount; t++)
						{
							if ((rxEthPack.CSGUSet.PSC2.sensors.sens[t].Interface == CSGU::sensorInterface::CSGU) &&
								(rxEthPack.CSGUSet.PSC2.sensors.sens[t].Address == CSGU::sensorAddress::MDVV))
							{
								infoCSGUPack.PSC2.mdvvOutState.dataWord = rxEthPack.CSGUSet.PSC2.sensors.singleSensor.mdvv.Sensor.DataToSen.mdvv.out;
							}

						}
					}

					break;
				}

				case (CSGU::typeCSGU::DCC1):
				{
					if ((rxEthPack.CSGUSet.DCC1.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.DCC1.header.TypePack == 0x01))
					{
						infoCSGUPack.DCC1.MAC_MCS[0]	= rxEthPack.CSGUSet.DCC1.header.MacSource[0];
						infoCSGUPack.DCC1.MAC_MCS[1]	= rxEthPack.CSGUSet.DCC1.header.MacSource[1];
						infoCSGUPack.DCC1.MAC_MCS[2]	= rxEthPack.CSGUSet.DCC1.header.MacSource[2];
						infoCSGUPack.DCC1.MAC_MCS[3]	= rxEthPack.CSGUSet.DCC1.header.MacSource[3];
						infoCSGUPack.DCC1.MAC_MCS[4]	= rxEthPack.CSGUSet.DCC1.header.MacSource[4];
						infoCSGUPack.DCC1.MAC_MCS[5]	= rxEthPack.CSGUSet.DCC1.header.MacSource[5];
						infoCSGUPack.DCC1.sessionID		= rxEthPack.CSGUSet.DCC1.header.SessionId;
						infoCSGUPack.DCC1.mode			= rxEthPack.CSGUSet.DCC1.header.Mode;
						infoCSGUPack.DCC1.sensorCount	= rxEthPack.CSGUSet.DCC1.header.SensorCount;

						for (uint8_t j = 0; j < rxEthPack.CSGUSet.DCC1.header.SensorCount; j++)
						{
							infoCSGUPack.DCC1.sensors.sens[j] = rxEthPack.CSGUSet.DCC1.sensors.sens[j];
						}
					}

					if ((rxEthPack.CSGUSet.DCC1.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.DCC1.header.TypePack == 0x02))
					{
						for (uint16_t t = 0; t < rxEthPack.CSGUSet.DCC1.header.SensorCount; t++)
						{
							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::bridge))
							{
								infoCSGUPack.DCC1.driveBridgeCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveBridgeFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::trolley))
							{
								infoCSGUPack.DCC1.driveTrolleyCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveTrolleyFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::FAG))
							{
								infoCSGUPack.DCC1.driveFAGCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveFAGFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::ARG))
							{
								infoCSGUPack.DCC1.driveARGCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveARGFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::MMRot))
							{
								infoCSGUPack.DCC1.driveMMRotCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveMMRotFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::TVM))
							{
								infoCSGUPack.DCC1.driveTVMCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveTVMFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::TVMRot))
							{
								infoCSGUPack.DCC1.driveTVMRotCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveTVMRotFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}

							if ((rxEthPack.CSGUSet.DCC1.sensors.sens[t].Interface == CSGU::sensorInterface::CAN2) &&
								(rxEthPack.CSGUSet.DCC1.sensors.sens[t].Address == CSGU::sensorAddress::LDMMM1))
							{
								infoCSGUPack.DCC1.driveLDMMMCtrlWord = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.ctrlWord;
								infoCSGUPack.DCC1.driveLDMMMFreq = rxEthPack.CSGUSet.DCC1.sensors.sens[t].Sensor.DataToSen.canopen.freq.frequency;
							}
						}
					}

					break;
				}


				case (CSGU::typeCSGU::DCC2):
				{
					if ((rxEthPack.CSGUSet.DCC2.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.DCC2.header.TypePack == 0x01))
					{
						infoCSGUPack.DCC2.MAC_MCS[0]	= rxEthPack.CSGUSet.DCC2.header.MacSource[0];
						infoCSGUPack.DCC2.MAC_MCS[1]	= rxEthPack.CSGUSet.DCC2.header.MacSource[1];
						infoCSGUPack.DCC2.MAC_MCS[2]	= rxEthPack.CSGUSet.DCC2.header.MacSource[2];
						infoCSGUPack.DCC2.MAC_MCS[3]	= rxEthPack.CSGUSet.DCC2.header.MacSource[3];
						infoCSGUPack.DCC2.MAC_MCS[4]	= rxEthPack.CSGUSet.DCC2.header.MacSource[4];
						infoCSGUPack.DCC2.MAC_MCS[5]	= rxEthPack.CSGUSet.DCC2.header.MacSource[5];
						infoCSGUPack.DCC2.sessionID		= rxEthPack.CSGUSet.DCC2.header.SessionId;
						infoCSGUPack.DCC2.mode			= rxEthPack.CSGUSet.DCC2.header.Mode;
						infoCSGUPack.DCC2.sensorCount	= rxEthPack.CSGUSet.DCC2.header.SensorCount;

						for (uint8_t j = 0; j < rxEthPack.CSGUSet.DCC2.header.SensorCount; j++)
						{
							infoCSGUPack.DCC2.sensors.sens[j] = rxEthPack.CSGUSet.DCC2.sensors.sens[j];
						}
					}

					if ((rxEthPack.CSGUSet.DCC2.header.DeviceID == 0x30) && (rxEthPack.CSGUSet.DCC2.header.TypePack == 0x02))
					{

					}

					break;
				}


				default: break;
			}
		}
		QApplication::processEvents();
	}

	pcap_close(handle);
}

void TransmitProcessing(unsigned int transmitLength)
{
	QApplication::processEvents();

	if(isBFUSconnect)
	{
		txSectionLock.lock();

		int m = pcap_sendpacket(handle, txEthPack.byte, transmitLength);

		txSectionLock.unlock();
	}
}

int checkCSGU()
{
	int result = 0;

	if ((rxEthPack.CSGUSet.PSC1.header.MacDist[0]==infoCSGUPack.PSC1.MAC[0])&&
		(rxEthPack.CSGUSet.PSC1.header.MacDist[1]==infoCSGUPack.PSC1.MAC[1])&&
		(rxEthPack.CSGUSet.PSC1.header.MacDist[2]==infoCSGUPack.PSC1.MAC[2])&&
		(rxEthPack.CSGUSet.PSC1.header.MacDist[3]==infoCSGUPack.PSC1.MAC[3])&&
		(rxEthPack.CSGUSet.PSC1.header.MacDist[4]==infoCSGUPack.PSC1.MAC[4])&&
		(rxEthPack.CSGUSet.PSC1.header.MacDist[5]==infoCSGUPack.PSC1.MAC[5]))
	{
		result = CSGU::typeCSGU::PSC1;
	}

	if ((rxEthPack.CSGUSet.PSC2.header.MacDist[0]==infoCSGUPack.PSC2.MAC[0])&&
		(rxEthPack.CSGUSet.PSC2.header.MacDist[1]==infoCSGUPack.PSC2.MAC[1])&&
		(rxEthPack.CSGUSet.PSC2.header.MacDist[2]==infoCSGUPack.PSC2.MAC[2])&&
		(rxEthPack.CSGUSet.PSC2.header.MacDist[3]==infoCSGUPack.PSC2.MAC[3])&&
		(rxEthPack.CSGUSet.PSC2.header.MacDist[4]==infoCSGUPack.PSC2.MAC[4])&&
		(rxEthPack.CSGUSet.PSC2.header.MacDist[5]==infoCSGUPack.PSC2.MAC[5]))
	{
		result = CSGU::typeCSGU::PSC2;
	}

	if ((rxEthPack.CSGUSet.DCC1.header.MacDist[0]==infoCSGUPack.DCC1.MAC[0])&&
		(rxEthPack.CSGUSet.DCC1.header.MacDist[1]==infoCSGUPack.DCC1.MAC[1])&&
		(rxEthPack.CSGUSet.DCC1.header.MacDist[2]==infoCSGUPack.DCC1.MAC[2])&&
		(rxEthPack.CSGUSet.DCC1.header.MacDist[3]==infoCSGUPack.DCC1.MAC[3])&&
		(rxEthPack.CSGUSet.DCC1.header.MacDist[4]==infoCSGUPack.DCC1.MAC[4])&&
		(rxEthPack.CSGUSet.DCC1.header.MacDist[5]==infoCSGUPack.DCC1.MAC[5]))
	{
		result = CSGU::typeCSGU::DCC1;
	}

	if ((rxEthPack.CSGUSet.DCC2.header.MacDist[0]==infoCSGUPack.DCC2.MAC[0])&&
		(rxEthPack.CSGUSet.DCC2.header.MacDist[1]==infoCSGUPack.DCC2.MAC[1])&&
		(rxEthPack.CSGUSet.DCC2.header.MacDist[2]==infoCSGUPack.DCC2.MAC[2])&&
		(rxEthPack.CSGUSet.DCC2.header.MacDist[3]==infoCSGUPack.DCC2.MAC[3])&&
		(rxEthPack.CSGUSet.DCC2.header.MacDist[4]==infoCSGUPack.DCC2.MAC[4])&&
		(rxEthPack.CSGUSet.DCC2.header.MacDist[5]==infoCSGUPack.DCC2.MAC[5]))
	{
		result = CSGU::typeCSGU::DCC2;
	}

	return result;
}

uint16_t getCRC16(const unsigned char *data, int size)
{
	static const unsigned short crc_16_table[] =
	{
		0x0000, 0x1081, 0x2102, 0x3183,
		0x4204, 0x5285, 0x6306, 0x7387,
		0x8408, 0x9489, 0xA50A, 0xB58B,
		0xC60C, 0xD68D, 0xE70E, 0xF78F
	};

	unsigned short crc=0xFFFF;
	int i, len = size;
	short int index;
	unsigned char ch;
	const unsigned char *ptr = (const unsigned char *)data;

	for(i=0;i<len;i++,ptr++)
	{
		ch = *ptr;
		index = (((crc) ^ (ch)) & 0xF);
		crc = (((crc) >> 4) & 0xFFF) ^ crc_16_table[index];
		ch >>=4;
		index = (((crc) ^ (ch)) & 0xF);
		crc = (((crc) >> 4) & 0xFFF) ^ crc_16_table[index];
	}

	return crc;
}

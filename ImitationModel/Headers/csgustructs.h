#ifndef CSGUSTRUCTS_H
#define CSGUSTRUCTS_H

#include <cstdint>
#include "pcap.h"

#pragma pack(push,1)

#define DCC_SENSOR_COUNT 12
#define PSC_SENSOR_COUNT 14

#define config_lenght 12
#define SENSOR_LENGTH 18
#define PSC_RX_LENGTH 26+2+SENSOR_LENGTH*PSC_SENSOR_COUNT
#define DCC_RX_LENGTH 26+2+SENSOR_LENGTH*DCC_SENSOR_COUNT
#define PSC_TX_LENGTH 26+2+SENSOR_LENGTH*PSC_SENSOR_COUNT*2
#define DCC_TX_LENGTH 26+2+SENSOR_LENGTH*DCC_SENSOR_COUNT*2

namespace CSGU
{
	enum typeCSGU
	{
		Void = 0,
		PSC1 = 1,
		PSC2 = 2,
		DCC1 = 3,
		DCC2 = 4
	};

	enum sensorInterface
	{
		CSGU = 0x00,
		CAN1 = 0x11,
		CAN2 = 0x12
	};

	enum sensorAddress
	{
		KBFUS = 0x0000,
		MDVV = 0x0001,
		bridge = 0x0203, //TMP
		trolley = 0x0303, //TMP
		FAG = 0x0403, //TMP
		ARG = 0x0503, //TMP
		MMRot = 0x0603, //TMP
		TVM = 0x0703, //TMP
		TVMRot = 0x0803, //TMP
		LDMMM1 = 0x0903, //TMP
		encBridge = 0x0501, //TMP
		encTrolley = 0x0601, //TMP
		encFAG = 0x0701, //TMP
		encARG = 0x0801, //TMP
		encMMRot = 0x0901, //TMP
		encTVM = 0x0A01, //TMP
		encTVMRot = 0x0B01, //TMP
		gaugeSensFAG = 0x0202, //TMP
		gaugeSensARG = 0x0302, //TMP
		gaugeSensLDMMM = 0x0402, //TMP
		IRIOM = 0x0104, //TMP
	};

	typedef union
	{
		struct
		{
			uint8_t seismicBrakeBridge	:1;
			uint8_t void0				:1;
			uint8_t powerSupplyDrives	:1;
			uint8_t siren				:1;
			uint8_t void1				:1;
			uint8_t void2				:1;
			uint8_t void3				:1;
			uint8_t void4				:1;
			uint8_t manualMode			:1;
			uint8_t void5				:1;
			uint8_t readyness			:1;
			uint8_t void6				:1;
			uint8_t emergencyStop		:1;
			uint8_t void7				:1;
			uint8_t deblock				:1;
		}PSC1;

		struct
		{
			uint8_t seismicBrakeTrolley	:1;
			uint8_t void0				:1;
			uint8_t powerSupplyDrives	:1;
			uint8_t void1				:1;
			uint8_t extBrakeFAG			:1;
			uint8_t extBrakeARG			:1;
			uint8_t extBrakeTVM			:1;
			uint8_t void2				:1;
			uint8_t manualMode			:1;
			uint8_t void3				:1;
			uint8_t readyness			:1;
			uint8_t void4				:1;
			uint8_t emergencyStop		:1;
			uint8_t void5				:1;
			uint8_t deblock				:1;
		}PSC2;

		uint16_t dataWord;
	} mdvv;
}

typedef union
{
	struct
	{
		uint8_t in0		:1;
		uint8_t in1		:1;
		uint8_t in2		:1;
		uint8_t in3		:1;
		uint8_t in4		:1;
		uint8_t in5		:1;
		uint8_t in6		:1;
		uint8_t in7		:1;
		uint8_t in8		:1;
		uint8_t in9		:1;
		uint8_t in10	:1;
		uint8_t in11	:1;
		uint8_t in12	:1;
		uint8_t in13	:1;
		uint8_t in14	:1;
		uint8_t in15	:1;
		uint8_t in16	:1;
		uint8_t in17	:1;
		uint8_t in18	:1;
		uint8_t in19	:1;
		uint8_t in20	:1;
		uint8_t in21	:1;
		uint8_t in22	:1;
		uint8_t in23	:1;
		uint8_t in24	:1;
		uint8_t in25	:1;
		uint8_t in26	:1;
		uint8_t in27	:1;
		uint8_t in28	:1;
		uint8_t in29	:1;
		uint8_t in30	:1;
		uint8_t in31	:1;
		uint8_t in32	:1;
		uint8_t in33	:1;
		uint8_t in34	:1;
		uint8_t in35	:1;
		uint8_t in36	:1;
		uint8_t in37	:1;
		uint8_t in38	:1;
		uint8_t in39	:1;
		uint8_t in40	:1;
		uint8_t in41	:1;
		uint8_t in42	:1;
		uint8_t in43	:1;
		uint8_t in44	:1;
		uint8_t in45	:1;
		uint8_t in46	:1;
		uint8_t in47	:1;
	}fld;
	uint8_t byteData[6];
	uint64_t longData;
}CANDataIRIOMIn;

typedef union
{
	struct
	{
		uint8_t B0 :1;
		uint8_t B1 :1;
		uint8_t B2 :1;
		uint8_t B3 :1;
		uint8_t B4 :1;
		uint8_t B5 :1;
		uint8_t B6 :1;
		uint8_t B7 :1;
		uint8_t B8 :1;
		uint8_t B9 :1;
		uint8_t B10 :1;
		uint8_t B11 :1;
		uint8_t B12 :1;
		uint8_t B13 :1;
		uint8_t B14 :1;
		uint8_t B15 :1;
	}fld;
	uint16_t word;
	uint8_t byte[2];
}Tword_bit;

typedef union
{
	struct
	{
		uint8_t Thermometr :1;
		uint8_t Timer      :1;
		uint8_t Err_Modul  :1;
		uint8_t ExtErr     :1;
		uint8_t NetErr     :1;
		uint8_t EepromErr  :1;
		uint8_t reserv1    :1;
		uint8_t reserv2    :1;
	}fld;
	uint8_t byte;
}TBfus_St;

typedef union
{
	struct
	{
		uint8_t Eth1_St :1;
		uint8_t Eth2_St :1;
		uint8_t CAN1_St :1;
		uint8_t CAN2_St :1;
		uint8_t RS485_St1 :1;
		uint8_t RS485_St2 :1;
		uint8_t CF_Status :1;
		uint8_t BfusStatusOut :1;
	}fld;
	uint8_t byte;
}TInterface_St;

typedef union
{
	struct
	{
		uint8_t out;
	}kbfus;
	struct
	{
		uint16_t out;
	}mdvv;
	union
	{
		struct
		{
			uint16_t ctrlWord;
			uint16_t frequency;
		}freq;
		struct
		{
			uint32_t PDO1;
			uint32_t PDO2;
			uint32_t PDO3;
		}genericDevice;
	}canopen;
}TDataToSensor;

typedef union
{
	struct
	{
		uint16_t  Temperature;
		uint8_t Time[7];
		uint8_t ins_st;
		TInterface_St IntSt;
	}kbfus;
	struct
	{
		uint8_t reserv;
		uint8_t in_1_low_st;
		uint8_t in_1_high_st;
		uint8_t in_2_low_st;
		uint8_t in_2_high_st;
		uint8_t out_low_st;
		uint8_t out_high_st;
	}mdvv;
	union
	{
		struct
		{
			uint32_t value;
		}encoder;
		struct
		{
			uint16_t value;
		}tenzo;
		struct
		{
			uint16_t statusWord;
			uint16_t freq;
		}freq;
		struct
		{
			CANDataIRIOMIn dataIn;
		}iriomIn;
		struct
		{
			uint32_t PDO1;
			uint32_t PDO2;
			uint32_t PDO3;
		}genericDevice;
	}canopen;
}TDataFromSensor;

typedef union
{
	struct
	{
		TBfus_St BfusErr;
		TInterface_St IntSt;
		uint8_t Eth1_Err;
		uint8_t Eth2_Err;
	}kbfus;
	struct
	{
		uint8_t ErrorMDVV;
	}mdvv;
	struct
	{
		uint32_t EmergncyObject;
		uint16_t EmergncyObject2;
		uint8_t EmergncyObject3;
		uint8_t Timeout;
	}canopen;
}TErrFromSensor;

typedef union
{
	struct
	{
		uint8_t Time[7];
		uint8_t Speed_C1C2;
		uint8_t DiagOut;
	}kbfus;
	struct
	{
		uint32_t PresetValue;
		uint8_t TimeAnwer;
	}canopen;
	struct
	{
		Tword_bit out_mask_commut[3];
		uint16_t  TimeAnwer;
		uint8_t set_underload;
	}canopen_miuvv;
}TSensorConfig;

typedef union
{
	TSensorConfig SenConfig; // use this type for config pack
	TDataToSensor DataToSen;   // use this type for data pack
	TDataFromSensor DataFromSen;   // use this type for data pack
	TErrFromSensor  ErrSensor;
	uint8_t byte[config_lenght];
	uint16_t word[config_lenght/2];
}TSensorInfo;

typedef struct
{
	uint16_t NumID;         // unique id of sensor
	uint8_t ConfigFlag;   // ----for config pack---
							  // 0b00000000 - no config
							  // 0bxxxxxxx1 - config
							  // 0bxxxxxx1x - save to sensor rom
							  // ----for data pack---
							  // reserv byte
							  // ---for error pack---
							  // reserv byte
	uint8_t Interface;    // 00 BFUS
							  // x1 CAN1
							  // x2 CAN2
							  // x = 0 CAN x = 1 CanOpen
							  // 03 04 RS485_1 RS485_2
							  // 05 06 1wire_1 1wire_2
	uint16_t Address;       //0x0000 KBFUS, 0x0001 MDVV 0x0002 MI
							  //0x0003 MDDV 0x0004 RMDV
							  //For Can - CanID
							  //For CanOpen  0xABCD
							  // AB - ID
							  // CD - type 01=Encoder 02=Weight 03=frequency transformer
							  //           04 - MiUVV In 05-MiUVV Out
							  // USS FREq - adress

	TSensorInfo Sensor;
} TSensorType;

typedef struct
{
	uint8_t MacDist[6];
	uint8_t MacSource[6];
	uint16_t  DataLenght;
	uint8_t DeviceID;  // ---for config pack-----
					   // 0x30 SKU
					   // ----for data pack------
					   // 0x20 TO1 0x21 TO2
					   // 0x30 SKU 0x40 SB 0x50 SD
	uint8_t TypePack;  // 0x01 - config 0x02 - data
	uint32_t SessionId;
	uint16_t Mode;
	uint16_t PacketDelay;
	uint16_t SensorCount;
}headerCSGU;

typedef union
{
	union
	{
		struct
		{
			headerCSGU header;
			union
			{
				struct
				{
					TSensorType kbfus;
					TSensorType mdvv;
					TSensorType iriomCabinet;
					TSensorType iriomRM;
					TSensorType encBridge;
					TSensorType encTrolley;
					TSensorType encFAG;
					TSensorType encARG;
					TSensorType encMMRot;
					TSensorType encTVM;
					TSensorType encTVMRot;
					TSensorType tenzoFAG;
					TSensorType tenzoARG;
					TSensorType tenzoLDMMM;
				} singleSensor;
				TSensorType sens[PSC_SENSOR_COUNT];
			}sensors;
			uint16_t CRC16;
		}PSC1;

		struct
		{
			headerCSGU header;
			union
			{
				struct
				{
					TSensorType kbfus;
					TSensorType mdvv;
					TSensorType iriomCabinet;
					TSensorType iriomRM;
					TSensorType encBridge;
					TSensorType encTrolley;
					TSensorType encFAG;
					TSensorType encARG;
					TSensorType encMMRot;
					TSensorType encTVM;
					TSensorType encTVMRot;
					TSensorType tenzoFAG;
					TSensorType tenzoARG;
					TSensorType tenzoLDMMM;
				} singleSensor;
				TSensorType sens[PSC_SENSOR_COUNT];
			}sensors;
			uint16_t CRC16;
		}PSC2;

		struct
		{
			headerCSGU header;
			union
			{
				struct
				{
					TSensorType kbfus;
					TSensorType iriomCabinet;
					TSensorType driveBridge;
					TSensorType driveTrolley;
					TSensorType driveFAG;
					TSensorType driveARG;
					TSensorType driveMMRot;
					TSensorType driveTVM;
					TSensorType driveTVMRot;
					TSensorType driveLDMMM;
				}singleSensor;
				TSensorType sens[DCC_SENSOR_COUNT];
			}sensors;
			uint16_t CRC16;
		}DCC1;

		struct
		{
			headerCSGU header;
			union
			{
				struct
				{
					TSensorType kbfus;
					TSensorType iriomCabinet;
				}singleSensor;
				TSensorType sens[DCC_SENSOR_COUNT];
			}sensors;
			uint16_t CRC16;
		}DCC2;
	}CSGUSet;
	uint16_t word[PSC_RX_LENGTH/2];
	uint8_t byte[PSC_RX_LENGTH];
} TToBfusPack;

typedef union
{
		union
		{
			struct
			{
				headerCSGU header;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType mdvv;
							TSensorType iriomCabinet;
							TSensorType iriomRM;
							TSensorType encBridge;
							TSensorType encTrolley;
							TSensorType encFAG;
							TSensorType encARG;
							TSensorType encMMRot;
							TSensorType encTVM;
							TSensorType encTVMRot;
							TSensorType tenzoFAG;
							TSensorType tenzoARG;
							TSensorType tenzoLDMMM;
						} singleSensor;
						TSensorType sens[PSC_SENSOR_COUNT];
					}sensors;
				}data;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType mdvv;
							TSensorType iriomCabinet;
							TSensorType iriomRM;
							TSensorType encBridge;
							TSensorType encTrolley;
							TSensorType encFAG;
							TSensorType encARG;
							TSensorType encMMRot;
							TSensorType encTVM;
							TSensorType encTVMRot;
							TSensorType tenzoFAG;
							TSensorType tenzoARG;
							TSensorType tenzoLDMMM;
						} singleSensor;
						TSensorType sens[PSC_SENSOR_COUNT];
					}sensors;
				}errors;
				uint16_t CRC16;
			}PSC1;

			struct
			{
				headerCSGU header;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType mdvv;
							TSensorType iriomCabinet;
							TSensorType iriomRM;
							TSensorType encBridge;
							TSensorType encTrolley;
							TSensorType encFAG;
							TSensorType encARG;
							TSensorType encMMRot;
							TSensorType encTVM;
							TSensorType encTVMRot;
							TSensorType tenzoFAG;
							TSensorType tenzoARG;
							TSensorType tenzoLDMMM;
						} singleSensor;
						TSensorType sens[PSC_SENSOR_COUNT];
					}sensors;
				}data;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType mdvv;
							TSensorType iriomCabinet;
							TSensorType iriomRM;
							TSensorType encBridge;
							TSensorType encTrolley;
							TSensorType encFAG;
							TSensorType encARG;
							TSensorType encMMRot;
							TSensorType encTVM;
							TSensorType encTVMRot;
							TSensorType tenzoFAG;
							TSensorType tenzoARG;
							TSensorType tenzoLDMMM;
						} singleSensor;
						TSensorType sens[PSC_SENSOR_COUNT];
					}sensors;
				}errors;
				uint16_t CRC16;
			}PSC2;

			struct
			{
				headerCSGU header;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType iriomCabinet;
							TSensorType driveBridge;
							TSensorType driveTrolley;
							TSensorType driveFAG;
							TSensorType driveARG;
							TSensorType driveMMRot;
							TSensorType driveTVM;
							TSensorType driveTVMRot;
							TSensorType driveLDMMM;
						}singleSensor;
						TSensorType sens[DCC_SENSOR_COUNT];
					}sensors;
				}data;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType iriomCabinet;
							TSensorType driveBridge;
							TSensorType driveTrolley;
							TSensorType driveFAG;
							TSensorType driveARG;
							TSensorType driveMMRot;
							TSensorType driveTVM;
							TSensorType driveTVMRot;
							TSensorType driveLDMMM;
						}singleSensor;
						TSensorType sens[DCC_SENSOR_COUNT];
					}sensors;
				}errors;
				uint16_t CRC16;
			}DCC1;

			struct
			{
				headerCSGU header;struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType iriomCabinet;
						}singleSensor;
						TSensorType sens[DCC_SENSOR_COUNT];
					}sensors;
				}data;
				struct
				{
					union
					{
						struct
						{
							TSensorType kbfus;
							TSensorType iriomCabinet;
						}singleSensor;
						TSensorType sens[DCC_SENSOR_COUNT];
					}sensors;
				}errors;
				uint16_t CRC16;
			}DCC2;
		}CSGUSet;
		uint16_t word[PSC_TX_LENGTH/2];
		uint8_t byte[PSC_TX_LENGTH];

		void clear()
		{
			for (uint16_t i = 0; i < PSC_TX_LENGTH; i++) { word[i] = 0;}
		}
} TFromBfusPack;

typedef struct
{
	struct
	{
		uint8_t MAC[6];
		uint8_t MAC_MCS[6];
		uint32_t sessionID;
		uint16_t mode;
		uint16_t sensorCount;
		CSGU::mdvv mdvvOutState;

		union
		{
			struct
			{
				TSensorType kbfus;
				TSensorType mdvv;
				TSensorType encBridge;
				TSensorType encTrolley;
				TSensorType encFAG;
				TSensorType encARG;
				TSensorType encMMRot;
				TSensorType encTVM;
				TSensorType encTVMRot;
				TSensorType tenzoFAG;
				TSensorType tenzoARG;
				TSensorType tenzoLDMMM;
				TSensorType iriomCabinet;
				TSensorType iriomRM;
			} singleSensor;
			TSensorType sens[PSC_SENSOR_COUNT];
		}sensors;
	}PSC1;

	struct
	{
		uint8_t MAC[6];
		uint8_t MAC_MCS[6];
		uint32_t sessionID;
		uint16_t mode;
		uint16_t sensorCount;
		CSGU::mdvv mdvvOutState;

		union
		{
			struct
			{
				TSensorType kbfus;
				TSensorType mdvv;
				TSensorType encBridge;
				TSensorType encTrolley;
				TSensorType encFAG;
				TSensorType encARG;
				TSensorType encMMRot;
				TSensorType encTVM;
				TSensorType encTVMRot;
				TSensorType tenzoFAG;
				TSensorType tenzoARG;
				TSensorType tenzoLDMMM;
				TSensorType iriomCabinet;
				TSensorType iriomRM;
			} singleSensor;
			TSensorType sens[PSC_SENSOR_COUNT];
		}sensors;
	}PSC2;

	struct
	{
		uint8_t MAC[6];
		uint8_t MAC_MCS[6];
		uint32_t sessionID;
		uint16_t mode;
		uint16_t sensorCount;
		uint16_t driveBridgeCtrlWord;
		uint16_t driveBridgeFreq;
		uint16_t driveTrolleyCtrlWord;
		uint16_t driveTrolleyFreq;
		uint16_t driveFAGCtrlWord;
		uint16_t driveFAGFreq;
		uint16_t driveARGCtrlWord;
		uint16_t driveARGFreq;
		uint16_t driveMMRotCtrlWord;
		uint16_t driveMMRotFreq;
		uint16_t driveTVMCtrlWord;
		uint16_t driveTVMFreq;
		uint16_t driveTVMRotCtrlWord;
		uint16_t driveTVMRotFreq;
		uint16_t driveLDMMMCtrlWord;
		uint16_t driveLDMMMFreq;

		union
		{
			struct
			{
				TSensorType kbfus;
				TSensorType driveBridge;
				TSensorType driveTrolley;
				TSensorType driveFAG;
				TSensorType driveARG;
				TSensorType driveMMRot;
				TSensorType driveTVM;
				TSensorType driveTVMRot;
				TSensorType driveLDMMM;
				TSensorType iriomCabinet;
			}singleSensor;
			TSensorType sens[DCC_SENSOR_COUNT];
		}sensors;
	}DCC1;

	struct
	{
		uint8_t MAC[6];
		uint8_t MAC_MCS[6];
		uint32_t sessionID;
		uint16_t mode;
		uint16_t sensorCount;

		union
		{
			struct
			{
				TSensorType kbfus;
				TSensorType iriomCabinet;
			}singleSensor;
			TSensorType sens[DCC_SENSOR_COUNT];
		}sensors;
	}DCC2;
}infoCSGU;

#pragma pack(pop)

#endif // CSGUSTRUCTS_H

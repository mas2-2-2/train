#ifndef DBINFO_H
#define DBINFO_H

#include <QString>

namespace localDatabaseInfo
{
	namespace constantID
	{
		static constexpr unsigned int bridgeAcceleration			= 1;
		static constexpr unsigned int trolleyAcceleration			= 2;
		static constexpr unsigned int FAGAcceleration				= 3;
		static constexpr unsigned int ARGAcceleration				= 4;
		static constexpr unsigned int MMRotAcceleration				= 5;
		static constexpr unsigned int TVMAcceleration				= 6;
		static constexpr unsigned int TVMRotAcceleration			= 7;
		static constexpr unsigned int LDMMM1Acceleration			= 8;
		static constexpr unsigned int LDMMM2Acceleration			= 9;
		static constexpr unsigned int accelerationConverCoef		= 10;
		static constexpr unsigned int delayIntBrakeRemoveBridge		= 11;
		static constexpr unsigned int delayIntBrakeApplyBridge		= 12;
		static constexpr unsigned int delayIntBrakeRemoveTrolley	= 13;
		static constexpr unsigned int delayIntBrakeApplyTrolley		= 14;
		static constexpr unsigned int delayIntBrakeRemoveFAG		= 15;
		static constexpr unsigned int delayIntBrakeApplyFAG			= 16;
		static constexpr unsigned int delayExtBrakeRemoveFAG		= 17;
		static constexpr unsigned int delayExtBrakeApplyFAG			= 18;
		static constexpr unsigned int delayIntBrakeRemoveARG		= 19;
		static constexpr unsigned int delayIntBrakeApplyARG			= 20;
		static constexpr unsigned int delayExtBrakeRemoveARG		= 21;
		static constexpr unsigned int delayExtBrakeApplyARG			= 22;
		static constexpr unsigned int delayIntBrakeRemoveMMRot		= 23;
		static constexpr unsigned int delayIntBrakeApplyMMRot		= 24;
		static constexpr unsigned int delayIntBrakeRemoveTVM		= 25;
		static constexpr unsigned int delayIntBrakeApplyTVM			= 26;
		static constexpr unsigned int delayExtBrakeRemoveTVM		= 27;
		static constexpr unsigned int delayExtBrakeApplyTVM			= 28;
		static constexpr unsigned int delayIntBrakeRemoveTVMRot		= 29;
		static constexpr unsigned int delayIntBrakeApplyTVMRot		= 30;
		static constexpr unsigned int delayIntBrakeRemoveLDMMM1		= 31;
		static constexpr unsigned int delayIntBrakeApplyLDMMM1		= 32;
		static constexpr unsigned int delayIntBrakeRemoveLDMMM2		= 33;
		static constexpr unsigned int delayIntBrakeApplyLDMMM2		= 34;
		static constexpr unsigned int reverseMovementBridge			= 35;
		static constexpr unsigned int reverseMovementTrolley		= 36;
		static constexpr unsigned int reverseMovementFAG			= 37;
		static constexpr unsigned int reverseMovementARG			= 38;
		static constexpr unsigned int reverseMovementMMRot			= 39;
		static constexpr unsigned int reverseMovementTVM			= 40;
		static constexpr unsigned int reverseMovementTVMRot			= 41;
		static constexpr unsigned int distForFixClosed				= 42;
	} //namespace constantID

	namespace signalID
	{
		static constexpr unsigned int bridgeEncoderA				= 1;
		static constexpr unsigned int bridgeEncoderB				= 2;
		static constexpr unsigned int trolleyEncoderA				= 3;
		static constexpr unsigned int trolleyEncoderB				= 4;
		static constexpr unsigned int FAGEncoderA					= 5;
		static constexpr unsigned int FAGEncoderB					= 6;
		static constexpr unsigned int ARGEncoderA					= 7;
		static constexpr unsigned int ARGEncoderB					= 8;
		static constexpr unsigned int MMRotEncoderA					= 9;
		static constexpr unsigned int MMRotEncoderB					= 10;
		static constexpr unsigned int TVMEncoderA					= 11;
		static constexpr unsigned int TVMEncoderB					= 12;
		static constexpr unsigned int TVMRotEncoderA				= 13;
		static constexpr unsigned int TVMRotEncoderB				= 14;
		static constexpr unsigned int FAGGaugeSensorA				= 15;
		static constexpr unsigned int FAGGaugeSensorB				= 16;
		static constexpr unsigned int ARGGaugeSensorA				= 17;
		static constexpr unsigned int ARGGaugeSensorB				= 18;
		static constexpr unsigned int LDMMMGaugeSensorA				= 19;
		static constexpr unsigned int LDMMMGaugeSensorB				= 20;
		static constexpr unsigned int bridgeDriveCB					= 101;
		static constexpr unsigned int trolleyDriveCB				= 102;
		static constexpr unsigned int MMRotDriveCB					= 103;
		static constexpr unsigned int TVMRotDriveCB					= 104;
		static constexpr unsigned int bridgeIntBrakeCB				= 105;
		static constexpr unsigned int trolleyIntBrakeCB				= 106;
		static constexpr unsigned int MMRotIntBrakeCB				= 107;
		static constexpr unsigned int TVMRotIntBrakeCB				= 108;
		static constexpr unsigned int bridgeFanCB					= 109;
		static constexpr unsigned int trolleyFanCB					= 110;
		static constexpr unsigned int MMRotIntBrakeDisengaged		= 111;
		static constexpr unsigned int TVMRotIntBrakeDisengaged		= 112;
		static constexpr unsigned int bridgeDriveFault				= 113;
		static constexpr unsigned int trolleyDriveFault				= 114;
		static constexpr unsigned int MMRotDriveFault				= 115;
		static constexpr unsigned int TVMRotDriveFault				= 116;
		static constexpr unsigned int DCC1CabinetClosed				= 117;
		static constexpr unsigned int DCC1IRIOMInPowerCtrl			= 118;
		static constexpr unsigned int limitSwitchAxis2ChA			= 119;
		static constexpr unsigned int limitSwitchAxis4ChA			= 120;
		static constexpr unsigned int bridgeIntBrakeDisengagedChA	= 121;
		static constexpr unsigned int limitSwitchAxis1ChA			= 122;
		static constexpr unsigned int limitSwitchAxis3ChA			= 123;
		static constexpr unsigned int trolleyIntBrakeDisengagedChA	= 124;
		static constexpr unsigned int FAGTopPositionChA				= 125;
		static constexpr unsigned int FAGIntBrakeDisengagedChA		= 126;
		static constexpr unsigned int FAGExtBrakeDisengagedChA		= 127;
		static constexpr unsigned int ARGExtBrakeDisengagedChA		= 128;
		static constexpr unsigned int MMRotAngle0ChA				= 129;
		static constexpr unsigned int MMRotAngleMore50ChA			= 130;
		static constexpr unsigned int MMRotAngleLess50ChA			= 131;
		static constexpr unsigned int TVMTopPositionChA				= 132;
		static constexpr unsigned int TVMTransportPositionChA		= 133;
		static constexpr unsigned int TVMRopeSlackChA				= 134;
		static constexpr unsigned int TVMRopeTensionChA				= 135;
		static constexpr unsigned int TVMExtBrakeDisengagedChA		= 136;
		static constexpr unsigned int TVMCableSlackChA				= 137;
		static constexpr unsigned int TVMRotAngleLess0ChA			= 138;
		static constexpr unsigned int TVMRotAngleMore315ChA			= 139;
		static constexpr unsigned int LDMMM1TopPositionChA			= 140;
		static constexpr unsigned int LDMMM1BottomPositionChA		= 141;
		static constexpr unsigned int LDMMM2TopPositionChA			= 142;
		static constexpr unsigned int LDMMM2BottomPositionChA		= 143;
		static constexpr unsigned int FAGDriveCB					= 201;
		static constexpr unsigned int ARGDriveCB					= 202;
		static constexpr unsigned int TVMDriveCB					= 203;
		static constexpr unsigned int LDMMM1DriveCB					= 204;
		static constexpr unsigned int LDMMM2DriveCB					= 205;
		static constexpr unsigned int FAGIntBrakeCB					= 206;
		static constexpr unsigned int ARGIntBrakeCB					= 207;
		static constexpr unsigned int TVMIntBrakeCB					= 208;
		static constexpr unsigned int LDMMM1IntBrakeCB				= 209;
		static constexpr unsigned int LDMMM2IntBrakeCB				= 210;
		static constexpr unsigned int FAGFanCB						= 211;
		static constexpr unsigned int ARGFanCB						= 212;
		static constexpr unsigned int TVMFanCB						= 213;
		static constexpr unsigned int ARGIntBrakeDisengaged			= 214;
		static constexpr unsigned int TVMIntBrakeDisengaged			= 215;
		static constexpr unsigned int LDMMM1IntBrakeDisengaged		= 216;
		static constexpr unsigned int LDMMM2IntBrakeDisengaged		= 217;
		static constexpr unsigned int FAGDriveFault					= 218;
		static constexpr unsigned int ARGDriveFault					= 219;
		static constexpr unsigned int TVMDriveFault					= 220;
		static constexpr unsigned int DCC2CabinetClosed				= 221;
		static constexpr unsigned int DCC2IRIOMInPowerCtrl			= 222;
		static constexpr unsigned int limitSwitchAxis2ChB			= 223;
		static constexpr unsigned int limitSwitchAxis4ChB			= 224;
		static constexpr unsigned int bridgeIntBrakeDisengagedChB	= 225;
		static constexpr unsigned int limitSwitchAxis1ChB			= 226;
		static constexpr unsigned int limitSwitchAxis3ChB			= 227;
		static constexpr unsigned int trolleyIntBrakeDisengagedChB	= 228;
		static constexpr unsigned int FAGTopPositionChB				= 229;
		static constexpr unsigned int FAGIntBrakeDisengagedChB		= 230;
		static constexpr unsigned int FAGExtBrakeDisengagedChB		= 231;
		static constexpr unsigned int ARGExtBrakeDisengagedChB		= 232;
		static constexpr unsigned int MMRotAngle0ChB				= 233;
		static constexpr unsigned int MMRotAngleMore50ChB			= 234;
		static constexpr unsigned int MMRotAngleLess50ChB			= 235;
		static constexpr unsigned int TVMTopPositionChB				= 236;
		static constexpr unsigned int TVMTransportPositionChB		= 237;
		static constexpr unsigned int TVMRopeSlackChB				= 238;
		static constexpr unsigned int TVMRopeTensionChB				= 239;
		static constexpr unsigned int TVMExtBrakeDisengagedChB		= 240;
		static constexpr unsigned int TVMCableSlackChB				= 241;
		static constexpr unsigned int TVMRotAngleLess0ChB			= 242;
		static constexpr unsigned int TVMRotAngleMore315ChB			= 243;
		static constexpr unsigned int LDMMM1TopPositionChB			= 244;
		static constexpr unsigned int LDMMM1BottomPositionChB		= 245;
		static constexpr unsigned int LDMMM2TopPositionChB			= 246;
		static constexpr unsigned int LDMMM2BottomPositionChB		= 247;
		static constexpr unsigned int seismicBrake1YB1CB			= 301;
		static constexpr unsigned int seismicBrake1YB3CB			= 302;
		static constexpr unsigned int seismicBrake2YB1CB			= 303;
		static constexpr unsigned int seismicBrake2YB3CB			= 304;
		static constexpr unsigned int PSC1CircBreakerRCCA			= 305;
		static constexpr unsigned int PSC1CircBreakerEC				= 306;
		static constexpr unsigned int PSC1CircBreakerIMSS			= 307;
		static constexpr unsigned int PSC1CircBreakerQF10			= 308;
		static constexpr unsigned int PSC1CircBreakerQF11			= 309;
		static constexpr unsigned int PSC1CircBreakerGV1			= 310;
		static constexpr unsigned int PSC1CircBreakerUPS			= 311;
		static constexpr unsigned int PSC1CircBreakerPLCRM			= 312;
		static constexpr unsigned int PSC1CircBreakerGV2			= 313;
		static constexpr unsigned int PSC1CircBreakerGV3			= 314;
		static constexpr unsigned int PSC1CircBreakerGV4			= 315;
		static constexpr unsigned int PSC1CircBreakerGV5			= 316;
		static constexpr unsigned int PSC1CircBreakerGV6			= 317;
		static constexpr unsigned int PSC1VoltCtrlIntBrakes			= 318;
		static constexpr unsigned int PSC1VoltCtrlPLC				= 319;
		static constexpr unsigned int PSC1VoltCtrlDiscSens			= 320;
		static constexpr unsigned int PSC1VoltCtrlRelSys			= 321;
		static constexpr unsigned int PSC1CabinetClosed				= 322;
		static constexpr unsigned int PSC1IRIOMInPowerCtrl			= 323;
		static constexpr unsigned int EmergStopRCCAChA				= 324;
		static constexpr unsigned int EmergStopPCCChA				= 325;
		static constexpr unsigned int EmergStopRMCabinetsChA		= 326;
		static constexpr unsigned int EmergStopRCCBChA				= 327;
		static constexpr unsigned int bridgeManualModeSwitchChA		= 328;
		static constexpr unsigned int trolleyManualModeSwitchChA	= 329;
		static constexpr unsigned int FAGManualModeSwitchChA		= 330;
		static constexpr unsigned int MMRotManualModeSwitchChA		= 331;
		static constexpr unsigned int TVMManualModeSwitchChA		= 332;
		static constexpr unsigned int TVMRotManualModeSwitchChA		= 333;
		static constexpr unsigned int CANRepeaterFaultChA			= 334;
		static constexpr unsigned int pwrFaultOfSensorsChA			= 335;
		static constexpr unsigned int RMCabinetsAreClosedChA		= 336;
		static constexpr unsigned int bridgeCabinetIsClosedChA		= 337;
		static constexpr unsigned int trolleyCabinetIsClosedChA		= 338;
		static constexpr unsigned int StopFromSKNPChA				= 339;
		static constexpr unsigned int SeismicFromSIAZChA			= 340;
		static constexpr unsigned int FireFromSAPPZChA				= 341;
		static constexpr unsigned int StopFromPSC2					= 342;
		static constexpr unsigned int SeismicFromPSC2				= 343;
		static constexpr unsigned int FireFromPSC2					= 344;
		static constexpr unsigned int seismicBrake1YB2CB			= 401;
		static constexpr unsigned int seismicBrake1YB4CB			= 402;
		static constexpr unsigned int seismicBrake2YB2CB			= 403;
		static constexpr unsigned int seismicBrake2YB4CB			= 404;
		static constexpr unsigned int PSC2CircBreakerRCCB			= 405;
		static constexpr unsigned int PSC2CircBreakerSTS			= 406;
		static constexpr unsigned int PSC2CircBreakerTVMS			= 407;
		static constexpr unsigned int PSC2CircBreakerQF10			= 408;
		static constexpr unsigned int PSC2CircBreakerQF11			= 409;
		static constexpr unsigned int PSC2CircBreakerGV1			= 410;
		static constexpr unsigned int PSC2CircBreakerUPS			= 411;
		static constexpr unsigned int PSC2CircBreakerPLCRM			= 412;
		static constexpr unsigned int PSC2CircBreakerGV2			= 413;
		static constexpr unsigned int PSC2CircBreakerGV3			= 414;
		static constexpr unsigned int PSC2CircBreakerGV4			= 415;
		static constexpr unsigned int PSC2CircBreakerGV5			= 416;
		static constexpr unsigned int PSC2CircBreakerGV6			= 417;
		static constexpr unsigned int PSC2VoltCtrlExtBrakes			= 418;
		static constexpr unsigned int PSC2VoltCtrlPLC				= 419;
		static constexpr unsigned int PSC2VoltCtrlDiscSens			= 420;
		static constexpr unsigned int PSC2VoltCtrlRelSys			= 421;
		static constexpr unsigned int PSC2CabinetClosed				= 422;
		static constexpr unsigned int PSC2IRIOMInPowerCtrl			= 423;
		static constexpr unsigned int EmergStopRCCAChB				= 424;
		static constexpr unsigned int EmergStopPCCChB				= 425;
		static constexpr unsigned int EmergStopRMCabinetsChB		= 426;
		static constexpr unsigned int EmergStopRCCBChB				= 427;
		static constexpr unsigned int bridgeManualModeSwitchChB		= 428;
		static constexpr unsigned int trolleyManualModeSwitchChB	= 429;
		static constexpr unsigned int FAGManualModeSwitchChB		= 430;
		static constexpr unsigned int MMRotManualModeSwitchChB		= 431;
		static constexpr unsigned int TVMManualModeSwitchChB		= 432;
		static constexpr unsigned int TVMRotManualModeSwitchChB		= 433;
		static constexpr unsigned int CANRepeaterFaultChB			= 434;
		static constexpr unsigned int pwrFaultOfSensorsChB			= 435;
		static constexpr unsigned int RMCabinetsAreClosedChB		= 436;
		static constexpr unsigned int bridgeCabinetIsClosedChB		= 437;
		static constexpr unsigned int trolleyCabinetIsClosedChB		= 438;
		static constexpr unsigned int StopFromSKNPChB				= 439;
		static constexpr unsigned int SeismicFromSIAZChB			= 440;
		static constexpr unsigned int FireFromSAPPZChB				= 441;
		static constexpr unsigned int StopFromPSC1					= 442;
		static constexpr unsigned int SeismicFromPSC1				= 443;
		static constexpr unsigned int FireFromPSC1					= 444;
		static constexpr unsigned int seismicBrake1YB1NOChA			= 501;
		static constexpr unsigned int seismicBrake1YB1NCChA			= 502;
		static constexpr unsigned int seismicBrake1YB2NOChA			= 503;
		static constexpr unsigned int seismicBrake1YB2NCChA			= 504;
		static constexpr unsigned int seismicBrake1YB3NOChA			= 505;
		static constexpr unsigned int seismicBrake1YB3NCChA			= 506;
		static constexpr unsigned int seismicBrake1YB4NOChA			= 507;
		static constexpr unsigned int seismicBrake1YB4NCChA			= 508;
		static constexpr unsigned int bridgeIntBrakeDisengagedRM	= 509;
		static constexpr unsigned int seismicBrake2YB1NOChA			= 510;
		static constexpr unsigned int seismicBrake2YB1NCChA			= 511;
		static constexpr unsigned int seismicBrake2YB2NOChA			= 512;
		static constexpr unsigned int seismicBrake2YB2NCChA			= 513;
		static constexpr unsigned int seismicBrake2YB3NOChA			= 514;
		static constexpr unsigned int seismicBrake2YB3NCChA			= 515;
		static constexpr unsigned int seismicBrake2YB4NOChA			= 516;
		static constexpr unsigned int seismicBrake2YB4NCChA			= 517;
		static constexpr unsigned int trolleyIntBrakeDisengagedRM	= 518;
		static constexpr unsigned int trolleyOnCorridorAxis1ChA		= 519;
		static constexpr unsigned int trolleyOnCorridorAxis2ChA		= 520;
		static constexpr unsigned int FAGTransportPositionChA		= 521;
		static constexpr unsigned int FAGMinimalSpeedZoneChA		= 523;
		static constexpr unsigned int FAGIntBrakeDisengagedRM		= 525;
		static constexpr unsigned int CrushFromCASChA				= 526;
		static constexpr unsigned int SelfDiagnosisCASChA			= 527;
		static constexpr unsigned int seismicBrake1YB1NCChB			= 601;
		static constexpr unsigned int seismicBrake1YB1NOChB			= 602;
		static constexpr unsigned int seismicBrake1YB2NCChB			= 603;
		static constexpr unsigned int seismicBrake1YB2NOChB			= 604;
		static constexpr unsigned int seismicBrake1YB3NCChB			= 605;
		static constexpr unsigned int seismicBrake1YB3NOChB			= 606;
		static constexpr unsigned int seismicBrake1YB4NCChB			= 607;
		static constexpr unsigned int seismicBrake1YB4NOChB			= 608;
		static constexpr unsigned int seismicBrake2YB1NCChB			= 609;
		static constexpr unsigned int seismicBrake2YB1NOChB			= 610;
		static constexpr unsigned int seismicBrake2YB2NCChB			= 611;
		static constexpr unsigned int seismicBrake2YB2NOChB			= 612;
		static constexpr unsigned int seismicBrake2YB3NCChB			= 613;
		static constexpr unsigned int seismicBrake2YB3NOChB			= 614;
		static constexpr unsigned int seismicBrake2YB4NCChB			= 615;
		static constexpr unsigned int seismicBrake2YB4NOChB			= 616;
		static constexpr unsigned int trolleyOnCorridorAxis1ChB		= 617;
		static constexpr unsigned int trolleyOnCorridorAxis2ChB		= 618;
		static constexpr unsigned int FAGTransportPositionChB		= 619;
		static constexpr unsigned int FAGMinimalSpeedZoneChB		= 621;
		static constexpr unsigned int FAGExtBrakeDisengagedRM		= 623;
		static constexpr unsigned int ARGExtBrakeDisengagedRM		= 624;
		static constexpr unsigned int TVMExtBrakeDisengagedRM		= 625;
		static constexpr unsigned int CrushFromCASChB				= 626;
		static constexpr unsigned int SelfDiagnosisCASChB			= 627;
	} //namespace signalID

	namespace tableName
	{
		static QString constant									= "constant";
		static QString signal									= "signal";
	} //namespace tableNames

	namespace tableFieldName
	{
		static QString constantValue							= "val";
		static QString signalNameRus							= "rusname";
		static QString signalNameEng							= "engname";
		static QString signalEmulate							= "emulat";
		static QString signalDefValue							= "defaultvalue";
		static QString signalTypeDevice							= "typedeviceid";
		static QString signalNumPin								= "numpin";
	} //namespace tableFieldName

	namespace signalTypeDevice
	{
		static constexpr unsigned int iriomPSC1					= 3;
		static constexpr unsigned int iriomPSC2					= 4;
		static constexpr unsigned int iriomDCC1					= 1;
		static constexpr unsigned int iriomDCC2					= 2;
		static constexpr unsigned int iriomRMChA				= 5;
		static constexpr unsigned int iriomRMChB				= 6;
		static constexpr unsigned int csguPSC1					= 7;
		static constexpr unsigned int csguPSC2					= 8;
	} //namespace signalTypeDevice
} //namespace localDatabaseInfo

namespace remoteDatabaseInfo
{
	namespace constantID
	{
		static constexpr unsigned int bridgeSpdToFreqCoeff		= 5;
		static constexpr unsigned int trolleySpdToFreqCoeff		= 11;
		static constexpr unsigned int FAGSpdToFreqCoeff			= 17;
		static constexpr unsigned int ARGSpdToFreqCoeff			= 23;
		static constexpr unsigned int MMRotSpdToFreqCoeff		= 28;
		static constexpr unsigned int TVMSpdToFreqCoeff			= 34;
		static constexpr unsigned int TVMRotSpdToFreqCoeff		= 40;
		static constexpr unsigned int LDMMMSpdToFreqCoeff		= 46;
		static constexpr unsigned int weightClusterCase			= 105;
		static constexpr unsigned int weightCluster				= 108;
		static constexpr unsigned int weightFA					= 110;
		static constexpr unsigned int weightLTB					= 111;
		static constexpr unsigned int weightFAInstLevelCtrl		= 113;
		static constexpr unsigned int weightRetrDropFA			= 114;
		static constexpr unsigned int weightPlug				= 115;
		static constexpr unsigned int weightMM					= 117;
		static constexpr unsigned int weightARG					= 303;
		static constexpr unsigned int weightFixSteeringLoad		= 308;
	} //namespace constantID

	namespace signalID
	{
		static constexpr unsigned int bridgeEncoderA			= 1;
		static constexpr unsigned int bridgeEncoderB			= 2;
		static constexpr unsigned int trolleyEncoderA			= 3;
		static constexpr unsigned int trolleyEncoderB			= 4;
		static constexpr unsigned int FAGEncoderA				= 5;
		static constexpr unsigned int FAGEncoderB				= 6;
		static constexpr unsigned int ARGEncoderA				= 7;
		static constexpr unsigned int ARGEncoderB				= 8;
		static constexpr unsigned int MMRotEncoderA				= 9;
		static constexpr unsigned int MMRotEncoderB				= 10;
		static constexpr unsigned int TVMEncoderA				= 11;
		static constexpr unsigned int TVMEncoderB				= 12;
		static constexpr unsigned int TVMRotEncoderA			= 13;
		static constexpr unsigned int TVMRotEncoderB			= 14;
		static constexpr unsigned int FAGGaugeSensorA			= 15;
		static constexpr unsigned int FAGGaugeSensorB			= 16;
		static constexpr unsigned int ARGGaugeSensorA			= 17;
		static constexpr unsigned int ARGGaugeSensorB			= 18;
		static constexpr unsigned int LDMMMGaugeSensorA			= 19;
		static constexpr unsigned int LDMMMGaugeSensorB			= 20;
	} //namespace signalID

	namespace tableName
	{
		static QString signal									= "signal";
		static QString constant									= "constant";
	} //namespace tableNames

	namespace tableFieldName
	{
		static QString signalCoeffB								= "koef_b";
		static QString signalCoeffC								= "koef_c";
		static QString constantVal								= "val";
	} //namespace tableFieldName

	namespace prodType
	{
		static constexpr unsigned int FA						= 1;
		static constexpr unsigned int Cluster					= 2;
		static constexpr unsigned int Plug						= 3;
		static constexpr unsigned int ClusterCase				= 4;
		static constexpr unsigned int DeviceRetrDropFA			= 5;
		static constexpr unsigned int DeviceFAInstLvlCtrl		= 6;
		static constexpr unsigned int LTB						= 7;
		static constexpr unsigned int FAImit					= 9;
	} //namespace prodType
} //namespace localDatabaseInfo

#endif // DBINFO_H

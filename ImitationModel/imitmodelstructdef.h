#ifndef IMITMODELSTRUCTDEF_H
#define IMITMODELSTRUCTDEF_H

#include <QTimer>
#include <QString>
#include "Headers/dbinfo.h"
#include "Headers/csgustructs.h"

#define TIMER_VALUE					10
#define SPEED_CONVERT_TO_ENCODER	1000*TIMER_VALUE/60000
#define OVERWEIGHT_FAG				300 //TMP
#define UNDERWEIGHT_FAG				80 //TMP
#define OVERWEIGHT_ARG				30 //TMP
#define UNDERWEIGHT_ARG				14 //TMP

struct discSignalSettTemplate
{
	unsigned int sigID;
	QString nameRus;
	QString nameEng;
	unsigned int typeDevice;
	unsigned int numberPin;
	bool emulate;
	int state;

	discSignalSettTemplate():
		sigID(0),
		nameRus(""),
		nameEng(""),
		emulate(false),
		state(0) {}

	void clear()
	{
		sigID = 0;
		nameRus = "";
		nameEng = "";
		emulate = false;
		state = 0;
	}

}; //struct discSignalSettTemplate

struct discSignalStatusStruct
{
	unsigned int id;
	unsigned int tDevice;
	unsigned int numPin;
	bool state;
}; //struct discSignalStatusStruct

struct specialEvent //TMP
{
	bool noCouplingFAG;
	bool noUncouplingFAG;
	bool overWeightFAG;
	bool underWeightFAG;
	bool noCouplingARG;
	bool noUncouplingARG;
	bool overWeightARG;
	bool underWeightARG;

	specialEvent():
		noCouplingFAG(false),
		noUncouplingFAG(false),
		overWeightFAG(false),
		underWeightFAG(false),
		noCouplingARG(false),
		noUncouplingARG(false),
		overWeightARG(false),
		underWeightARG(false) {}
}; //struct specialEvent

struct IRIOMProcData
{
	CANDataIRIOMIn iriomPSC1;
	CANDataIRIOMIn iriomPSC2;
	CANDataIRIOMIn iriomDCC1;
	CANDataIRIOMIn iriomDCC2;
	CANDataIRIOMIn iriomRMChA;
	CANDataIRIOMIn iriomRMChB;

	void clear()
	{
		iriomPSC1.longData = 0;
		iriomPSC2.longData = 0;
		iriomDCC1.longData = 0;
		iriomDCC2.longData = 0;
		iriomRMChA.longData = 0;
		iriomRMChB.longData = 0;
	}


}; //struct IRIOMData

struct weightConstants
{
	double weightClusterCase;
	double weightCluster;
	double weightFA;
	double weightLTB;
	double weightFAInstLevelCtrl;
	double weightRetrDropFA;
	double weightPlug;
	double weightMM;
	double weightARG;
	double weightFixSteeringLoad;
}; //struct weightConstants

struct modelConstants
{
        double extBrakeRemDelayFAG;
        double extBrakeApplDelayFAG;
        double extBrakeRemDelayARG;
        double extBrakeApplDelayARG;
        double extBrakeRemDelayTVM;
        double extBrakeApplDelayTVM;
	double distFixClosedState;
	weightConstants weights;
}; //struct modelConstants

#endif // IMITMODELSTRUCTDEF_H

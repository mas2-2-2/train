#ifndef MODELMP_H
#define MODELMP_H

#include <QObject>
#include <QtSql>
#include <QTimer>
#include "Mech/bridgemech.h"
#include "Mech/trolleymech.h"
#include "Mech/fagmech.h"
#include "Mech/argmech.h"
#include "Mech/mmrotmech.h"
#include "Mech/tvmmech.h"
#include "Mech/tvmrotmech.h"
#include "Mech/ldmmmmech.h"
#include "Mech/otherdiscsignalsmech.h"
#include "ethernetexecute.h"
#include "Modbus/modbustcpclass.h"
#include "Headers/modbusstructs.h"

class modelMP : public QObject
{
	Q_OBJECT

	public:
		explicit modelMP(QObject *parent = nullptr);
		~modelMP();

		void setMechPos(mech::mechType typeMech, mech::mechChannel ch, double pos);
		void setSingleDiscSignalState(unsigned int signalID, bool state);
		allMechInfo* getMechInfoPtr() { return mechInfoPtr; };
		void getDiscSigState(QMap<QString, bool> *map);
		void setSpecialEvent(specialEvent events) { localEvent = events; } //TMP

	private:
		QTimer *timer;

		modelConstants *constants;
		mechConstants *mechConst;
		allMechInfo *mechInfoPtr;

		ModbusTCPClass *icpconClient;

		specialEvent localEvent; //TMP
		QList<unsigned int> tmpDiscList; //TMP

		IRIOMProcData *iriomData;
		CSGU::mdvv mdvvPSC1;
		CSGU::mdvv mdvvPSC2;

		icpconInputs icpconInState;
		icpconOutputs icpconOutState;

		IGenericMech *bridge;
		IGenericMech *trolley;
		IGenericMech *FAG;
		IGenericMech *ARG;
		IGenericMech *MMRot;
		IGenericMech *TVM;
		IGenericMech *TVMRot;
		IGenericMech *LDMMM;
		IGenericMech *otherDiscSignals;

		QSqlDatabase localDB;
		QSqlDatabase remoteDB;
		QSqlQuery *localQuery;
		QSqlQuery *remoteQuery;
		QSqlQuery *prodQuery;

		void procWeightOnMech();
		void procDiscSignals();
		void procMDVV();
		void loadSettings();
		void loadConstants();
		void loadSignals();
		void loadSensorsData();
		void saveSettings();
		void saveSingleValue(QString tableName, QString fieldName, unsigned int ID, double value);
		discSignalSettTemplate* loadSingleSignalSett(discSignalSettTemplate *sigStr, unsigned int sigID);

		void makeAndTransmitPCS1Pack();
		void makeAndTransmitPCS2Pack();
		void makeAndTransmitDCC1Pack();
		void makeAndTransmitDCC2Pack();

		QVariant getSingleValueLocalDB(QString tableName, QString fieldName, unsigned int ID);
		QVariant getSingleValueRemoteDB(QString tableName, QString fieldName, unsigned int ID);

	signals:

	public slots:

	private slots:
		void procData();
		void pullFAGExtBrakeUp();
		void pushFAGExtBrakeDown();
		void pullARGExtBrakeUp();
		void pushARGExtBrakeDown();
		void pullTVMExtBrakeUp();
		void pushTVMExtBrakeDown();
};

#endif // MODELMP_H

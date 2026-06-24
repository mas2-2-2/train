#ifndef TRAINERDLG_H
#define TRAINERDLG_H

#include <QMainWindow>
#include <QValidator>

#include "ImitationModel/modelmp.h"
#include "dbconnection.h"
#include "form_imss.h"
#include "form_tvms.h"
#include "translatedlg.h"
#include "aboutappdlg.h"

#define UI_TIMER_VALUE 50

namespace Ui
{
	class trainerDlg;
}

class trainerDlg : public QMainWindow
{
	Q_OBJECT

	public:
		explicit trainerDlg(QWidget *parent = 0);
		~trainerDlg();

	private:
		Ui::trainerDlg *ui;
		QTimer *uiTimer;
		QTranslator* translator;
		QMap<QString, bool> *discSigStateMap;

		specialEvent ev; //TMP

		modelMP *model;
		allMechInfo *infoPtr;
		dbConnection *dbConn;
        
		Form_IMSS* formIMSS;
		Form_TVMS* formTVMS;
		translateDlg *transDlg;
		AboutAppDlg *aboutApp;

		void setDiscSignalsState();

	signals:

	public slots:

	private slots:
		void makeModel();
		void dropModel();
		void procPosInput();
		void procData();
		void procDiscSigClick(int state);
		void procSpecialEvent(int state); //TMP
        void openTVMSform();
        void openIMSSform();
		void openTransDlg();
		void openAboutAppDlg();
        void on_pushButton_clicked();
};

#endif // TRAINERDLG_H

#include "trainerdlg.h"
#include "ui_trainerdlg.h"

trainerDlg::trainerDlg(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::trainerDlg)
{
	translator = new QTranslator;

	QString settPath(QDir::currentPath() + QDir::separator() + QString("config") + QDir::separator() + QString("settings.ini"));
	QSettings settLoader(settPath, QSettings::IniFormat);
	int language = settLoader.value("Language/Lang", -1).toInt();

	if(language == 0)
	{
		translator->load(QDir::currentPath() + "/Translations/translate_en.qm");
		qApp->installTranslator(translator);
	}

	model = nullptr;
	infoPtr = nullptr;
	uiTimer = new QTimer;
	discSigStateMap = new QMap<QString, bool>;
	dbConn = new dbConnection();
	dbConn->makeAndOpenDBConnection();
	initEthernet();

	ui->setupUi(this);

    formTVMS = new Form_TVMS();
    formIMSS = new Form_IMSS();
	transDlg = new translateDlg();
	aboutApp = new AboutAppDlg();
	transDlg->setLanguage(language);

	ui->bridgeEncEditA->setValidator(new QDoubleValidator(ui->bridgeEncEditA));
	ui->bridgeEncEditB->setValidator(new QDoubleValidator(ui->bridgeEncEditB));
	ui->trolleyEncEditA->setValidator(new QDoubleValidator(ui->trolleyEncEditA));
	ui->trolleyEncEditB->setValidator(new QDoubleValidator(ui->trolleyEncEditB));
	ui->FAGEncEditA->setValidator(new QDoubleValidator(ui->FAGEncEditA));
	ui->FAGEncEditB->setValidator(new QDoubleValidator(ui->FAGEncEditB));
	ui->ARGEncEditA->setValidator(new QDoubleValidator(ui->ARGEncEditA));
	ui->ARGEncEditB->setValidator(new QDoubleValidator(ui->ARGEncEditB));
	ui->MMRotEncEditA->setValidator(new QDoubleValidator(ui->MMRotEncEditA));
	ui->MMRotEncEditB->setValidator(new QDoubleValidator(ui->MMRotEncEditB));
	ui->TVMEncEditA->setValidator(new QDoubleValidator(ui->TVMEncEditA));
	ui->TVMEncEditB->setValidator(new QDoubleValidator(ui->TVMEncEditB));
	ui->TVMRotEncEditA->setValidator(new QDoubleValidator(ui->TVMRotEncEditA));
	ui->TVMRotEncEditB->setValidator(new QDoubleValidator(ui->TVMRotEncEditB));

	connect(uiTimer, SIGNAL(timeout()), this, SLOT(procData()));
	connect(ui->createModelButton, SIGNAL(clicked(bool)), this, SLOT(makeModel()));
	connect(ui->dropModelButton, SIGNAL(clicked(bool)), this, SLOT(dropModel()));
    connect(ui->pushButton_TVMS, SIGNAL(clicked(bool)), this, SLOT(openTVMSform()));
    connect(ui->pushButton_IMSS, SIGNAL(clicked(bool)), this, SLOT(openIMSSform()));
	connect(ui->appLangBtn, SIGNAL(clicked(bool)), this, SLOT(openTransDlg()));
	connect(ui->aboutAppBtn, SIGNAL(clicked(bool)), this, SLOT(openAboutAppDlg()));

	connect(ui->bridgeEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->bridgeEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->trolleyEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->trolleyEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->FAGEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->FAGEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->ARGEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->ARGEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->MMRotEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->MMRotEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->TVMEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->TVMEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->TVMRotEncEditA, SIGNAL(returnPressed()), this, SLOT(procPosInput()));
	connect(ui->TVMRotEncEditB, SIGNAL(returnPressed()), this, SLOT(procPosInput()));

	uiTimer->start(UI_TIMER_VALUE);
}

trainerDlg::~trainerDlg()
{
	uiTimer->stop();
	if (model != nullptr) delete model;
	dbConn->closeDBConnection();
	delete uiTimer;
	delete discSigStateMap;
	delete dbConn;
	delete formTVMS;
	delete formIMSS;
	delete transDlg;
	delete aboutApp;
	delete translator;
	delete ui;
}

void trainerDlg::makeModel()
{
	model = new modelMP();

	if (model)
	{
		ui->label->setText(tr("Модель успешно создана"));
		infoPtr = model->getMechInfoPtr();
		model->getDiscSigState(discSigStateMap);
		setDiscSignalsState();

		QList<QCheckBox *> listCheckBox = ui->RMSignalsTab->findChildren<QCheckBox *>();

		foreach (QCheckBox *checkBox, listCheckBox)
		{
			connect(checkBox, SIGNAL(stateChanged(int)), this, SLOT(procDiscSigClick(int)));
		}

		connect(ui->seNoCouplingFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seNoUncouplingFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seOverWeightFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seUnderWeightFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seNoCouplingARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seNoUncouplingARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seOverWeightARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		connect(ui->seUnderWeightARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));

		ui->createModelButton->setEnabled(false);
		ui->dropModelButton->setEnabled(true);
	}
	else
	{
		ui->label->setText(tr("Ошибка создания модели"));
	}
}

void trainerDlg::dropModel()
{
	if (model != nullptr)
	{
		QList<QCheckBox *> listCheckBox = ui->RMSignalsTab->findChildren<QCheckBox *>();

		foreach (QCheckBox *checkBox, listCheckBox)
		{
			disconnect(checkBox, SIGNAL(stateChanged(int)), this, SLOT(procDiscSigClick(int)));
		}

		disconnect(ui->seNoCouplingFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seNoUncouplingFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seOverWeightFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seUnderWeightFAG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seNoCouplingARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seNoUncouplingARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seOverWeightARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));
		disconnect(ui->seUnderWeightARG, SIGNAL(stateChanged(int)), this, SLOT(procSpecialEvent(int)));

		delete model;
		model = nullptr;
		infoPtr = nullptr;
		ui->label->setText(tr("Модель успешно удалена"));
		ui->createModelButton->setEnabled(true);
		ui->dropModelButton->setEnabled(false);
	}
}

void trainerDlg::setDiscSignalsState()
{
	QCheckBox *tmpCheckBox = nullptr;
	QMap<QString, bool>::iterator it;

	for(it = discSigStateMap->begin(); it != discSigStateMap->end(); it++)
	{
		tmpCheckBox = ui->RMSignalsTab->findChild<QCheckBox *>(it.key());
		if (tmpCheckBox)
		{
			if (it.value())
			{
				tmpCheckBox->setCheckState(Qt::CheckState::Checked);
			}
			else
			{

				tmpCheckBox->setCheckState(Qt::CheckState::Unchecked);
			}
		}
	}
}

void trainerDlg::procData()
{
	if (infoPtr != nullptr)
	{
		ui->bridgePosEncA->setText(QVariant(infoPtr->bridge.encoderChA).toString());
		ui->bridgePosEncB->setText(QVariant(infoPtr->bridge.encoderChB).toString());
		ui->trolleyPosEncA->setText(QVariant(infoPtr->trolley.encoderChA).toString());
		ui->trolleyPosEncB->setText(QVariant(infoPtr->trolley.encoderChB).toString());
		ui->FAGPosEncA->setText(QVariant(infoPtr->FAG.encoderChA).toString());
		ui->FAGPosEncB->setText(QVariant(infoPtr->FAG.encoderChB).toString());
		ui->ARGPosEncA->setText(QVariant(infoPtr->ARG.encoderChA).toString());
		ui->ARGPosEncB->setText(QVariant(infoPtr->ARG.encoderChB).toString());
		ui->MMRotPosEncA->setText(QVariant(infoPtr->MMRot.encoderChA).toString());
		ui->MMRotPosEncB->setText(QVariant(infoPtr->MMRot.encoderChB).toString());
		ui->TVMPosEncA->setText(QVariant(infoPtr->TVM.encoderChA).toString());
		ui->TVMPosEncB->setText(QVariant(infoPtr->TVM.encoderChB).toString());
		ui->TVMRotPosEncA->setText(QVariant(infoPtr->TVMRot.encoderChA).toString());
		ui->TVMRotPosEncB->setText(QVariant(infoPtr->TVMRot.encoderChB).toString());
	}
	else
	{
		ui->bridgePosEncA->setText(tr("Нет данных"));
		ui->bridgePosEncB->setText(tr("Нет данных"));
		ui->trolleyPosEncA->setText(tr("Нет данных"));
		ui->trolleyPosEncB->setText(tr("Нет данных"));
		ui->FAGPosEncA->setText(tr("Нет данных"));
		ui->FAGPosEncB->setText(tr("Нет данных"));
		ui->ARGPosEncA->setText(tr("Нет данных"));
		ui->ARGPosEncB->setText(tr("Нет данных"));
		ui->MMRotPosEncA->setText(tr("Нет данных"));
		ui->MMRotPosEncB->setText(tr("Нет данных"));
		ui->TVMPosEncA->setText(tr("Нет данных"));
		ui->TVMPosEncB->setText(tr("Нет данных"));
		ui->TVMRotPosEncA->setText(tr("Нет данных"));
		ui->TVMRotPosEncB->setText(tr("Нет данных"));
	}

	if (model != nullptr)
	{
		model->setSpecialEvent(ev);
	}
}

void trainerDlg::procPosInput()
{
	QLineEdit *tmpEdit = qobject_cast<QLineEdit*>(QObject::sender());
	mech::mechType tmpType = mech::mechType::voidMech;
	mech::mechChannel tmpChannel = mech::mechChannel::noChannel;
	double position = 0;

	if (tmpEdit->objectName() == "bridgeEncEditA")
	{
		tmpType = mech::mechType::bridge;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "bridgeEncEditB")
	{
		tmpType = mech::mechType::bridge;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "trolleyEncEditA")
	{
		tmpType = mech::mechType::trolley;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "trolleyEncEditB")
	{
		tmpType = mech::mechType::trolley;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "FAGEncEditA")
	{
		tmpType = mech::mechType::FAG;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "FAGEncEditB")
	{
		tmpType = mech::mechType::FAG;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "ARGEncEditA")
	{
		tmpType = mech::mechType::ARG;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "ARGEncEditB")
	{
		tmpType = mech::mechType::ARG;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "MMRotEncEditA")
	{
		tmpType = mech::mechType::MMRot;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "MMRotEncEditB")
	{
		tmpType = mech::mechType::MMRot;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "TVMEncEditA")
	{
		tmpType = mech::mechType::TVM;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "TVMEncEditB")
	{
		tmpType = mech::mechType::TVM;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "TVMRotEncEditA")
	{
		tmpType = mech::mechType::TVMRot;
		tmpChannel = mech::mechChannel::channelA;
		position = tmpEdit->text().toDouble();
	}
	if (tmpEdit->objectName() == "TVMRotEncEditB")
	{
		tmpType = mech::mechType::TVMRot;
		tmpChannel = mech::mechChannel::channelB;
		position = tmpEdit->text().toDouble();
	}

	tmpEdit->setText("");

	if (model != nullptr) model->setMechPos(tmpType, tmpChannel, position);
}

void trainerDlg::procDiscSigClick(int state)
{
	QString name = QObject::sender()->objectName();
	bool tarState = state ? true : false;

	if (name.contains("discSig"))
	{
		name.remove("discSig");
		if (model != nullptr) model->setSingleDiscSignalState(name.toInt(), tarState);
	}
}

void trainerDlg::openTVMSform()
{
    if(!formTVMS->isVisible())
        formTVMS->setVisible(true);
    else                                //.2406 добавил закрытие tvms-формы по той же кнопке
        formTVMS->setVisible(false);
}

void trainerDlg::openIMSSform()
{
    if(!formIMSS->isVisible())
        formIMSS->setVisible(true);
    else                                //.2406 добавил закрытие imss-формы по той же кнопке
        formIMSS->setVisible(false);
}

void trainerDlg::openTransDlg()
{
    if(!transDlg->isVisible())
        transDlg->setVisible(true);
    else                                //.2406 добавил закрытие transDlg-формы по той же кнопке
        transDlg->setVisible(false);
}

void trainerDlg::openAboutAppDlg()
{
    if(!aboutApp->isVisible())
        aboutApp->setVisible(true);
    else                                //.2406 добавил закрытие aboutApp-формы по той же кнопке
        aboutApp->setVisible(false);
}

void trainerDlg::procSpecialEvent(int state)
{
	QString name = QObject::sender()->objectName();
	bool tarState = state ? true : false;

	if (name == "seNoCouplingFAG") { ev.noCouplingFAG = tarState; }
	if (name == "seNoUncouplingFAG") { ev.noUncouplingFAG = tarState; }
	if (name == "seOverWeightFAG") { ev.overWeightFAG = tarState; }
	if (name == "seUnderWeightFAG") { ev.underWeightFAG = tarState; }
	if (name == "seNoCouplingARG") { ev.noCouplingARG = tarState; }
	if (name == "seNoUncouplingARG") { ev.noUncouplingARG = tarState; }
	if (name == "seOverWeightARG") { ev.overWeightARG = tarState; }
	if (name == "seUnderWeightARG") { ev.underWeightARG = tarState; }
}

void trainerDlg::on_pushButton_clicked()
{

}


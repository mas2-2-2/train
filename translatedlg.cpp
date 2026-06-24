#include "translatedlg.h"
#include "ui_translatedlg.h"

translateDlg::translateDlg(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::translateDlg)
{
	ui->setupUi(this);

	connect(ui->rusLangBtn, SIGNAL(clicked(bool)), this, SLOT(rusBtnClick()));
	connect(ui->engLangBtn, SIGNAL(clicked(bool)), this, SLOT(engBtnClick()));
	connect(ui->closeBtn, SIGNAL(clicked(bool)), this, SLOT(closeBtnClick()));
	connect(ui->okBtn, SIGNAL(clicked(bool)), this, SLOT(okBtnClick()));
}

translateDlg::~translateDlg()
{
	delete ui;
}

void translateDlg::setLanguage(int lang)
{
	if (lang)
	{
		QFont rusFont = this->ui->rusLangBtn->font();
		QFont engFont = this->ui->engLangBtn->font();
		rusFont.setUnderline(true);
		rusFont.setBold(true);
		engFont.setUnderline(false);
		engFont.setBold(false);
		ui->rusLangBtn->setFont(rusFont);
		ui->engLangBtn->setFont(engFont);
	}
	else
	{
		QFont rusFont = this->ui->rusLangBtn->font();
		QFont engFont = this->ui->engLangBtn->font();
		rusFont.setUnderline(false);
		rusFont.setBold(false);
		engFont.setUnderline(true);
		engFont.setBold(true);
		ui->rusLangBtn->setFont(rusFont);
		ui->engLangBtn->setFont(engFont);
	}
}

void translateDlg::rusBtnClick()
{
	language = 1;
	QFont rusFont = this->ui->rusLangBtn->font();
	QFont engFont = this->ui->engLangBtn->font();
	rusFont.setUnderline(true);
	rusFont.setBold(true);
	engFont.setUnderline(false);
	engFont.setBold(false);
	ui->rusLangBtn->setFont(rusFont);
	ui->engLangBtn->setFont(engFont);
}

void translateDlg::engBtnClick()
{
	language = 0;
	QFont rusFont = this->ui->rusLangBtn->font();
	QFont engFont = this->ui->engLangBtn->font();
	rusFont.setUnderline(false);
	rusFont.setBold(false);
	engFont.setUnderline(true);
	engFont.setBold(true);
	ui->rusLangBtn->setFont(rusFont);
	ui->engLangBtn->setFont(engFont);
}

void translateDlg::closeBtnClick()
{
	this->close();
}

void translateDlg::okBtnClick()
{
	QString settPath(QDir::currentPath() + QDir::separator() + QString("config") + QDir::separator() + QString("settings.ini"));
	QSettings settLoader(settPath, QSettings::IniFormat);

	settLoader.setValue("Language/Lang", language);
	this->close();
}

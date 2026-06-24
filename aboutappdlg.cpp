#include "aboutappdlg.h"
#include "ui_aboutappdlg.h"

AboutAppDlg::AboutAppDlg(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::AboutAppDlg)
{
	this->setWindowFlags(Qt::Window | Qt::WindowStaysOnTopHint | Qt::CustomizeWindowHint | Qt::WindowTitleHint);
	this->setAttribute(Qt::WA_DeleteOnClose);

	ui->setupUi(this);

	QRect rect = QGuiApplication::primaryScreen()->availableGeometry();
	QPoint center = rect.center();
	center.setX(center.x() - (this->width()/2));
	center.setY(center.y() - (this->height()/2));
	move(center);
}

AboutAppDlg::~AboutAppDlg()
{
	delete ui;
}

void AboutAppDlg::keyPressEvent(QKeyEvent *pe)
{
	switch (pe->key())
	{
		case Qt::Key_Escape:
			 this->setVisible(false);
		break;

		default:
		break;
	}
}

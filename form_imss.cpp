#include "form_imss.h"
#include "ui_form_imss.h"


Form_IMSS::Form_IMSS(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form_IMSS)
{   
    this->setWindowFlags(Qt::Window | Qt::WindowStaysOnTopHint | Qt::CustomizeWindowHint | Qt::WindowTitleHint);
    this->setAttribute(Qt::WA_DeleteOnClose);

    ui->setupUi(this);

	//QDesktopWidget desktop;
	//QRect rect = desktop.availableGeometry(desktop.primaryScreen());
	QRect rect = QGuiApplication::primaryScreen()->availableGeometry();
    QPoint center = rect.center();
    center.setX(center.x() - (this->width()/2));
    center.setY(center.y() - (this->height()/2));
    move(center);

    packet.fld.packetLenght = 0x09;
    packet.fld.m_sender = 0x5A;
    packet.fld.protocolNumber = 0x01;
    packet.fld.packetType = 0x03;
    packet.fld.stateIMSS = 0x01;
    packet.fld.diagnosticData[0] = 0x00;
    packet.fld.diagnosticData[1] = 0x00;

    tcpServer = new QTcpServer(this);
    connect(tcpServer, SIGNAL(newConnection()), this, SLOT(tcpServerNewConnection()));
    tcpServer->listen(QHostAddress::Any, 50000);
}

Form_IMSS::~Form_IMSS()
{
    delete ui;
}


void Form_IMSS::keyPressEvent(QKeyEvent *pe)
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

void Form_IMSS::tcpServerNewConnection()
{
    serverSocket = tcpServer->nextPendingConnection();

    connect(serverSocket, SIGNAL(readyRead()), this, SLOT(serverSlotReadyRead()));
    connect(serverSocket, SIGNAL(disconnected()), this, SLOT(serverSlotDisconnected()));
}

void Form_IMSS::serverSlotReadyRead()
{
    int packetSize = serverSocket->bytesAvailable();
    if(packetSize > 0)
    {
        QByteArray buffer;
        buffer = serverSocket->readAll();

        packet.fld.stateIMSS = 0x00;
        packet.fld.diagnosticData[0] = 0x00;
        packet.fld.diagnosticData[1] = 0x00;

        if(this->ui->radioButton_ready->isChecked())
            packet.fld.stateIMSS = 0x01;
        else if(this->ui->radioButton_work->isChecked())
            packet.fld.stateIMSS = 0x02;
        else
            packet.fld.stateIMSS = 0x03;

        if(this->ui->checkBox->isChecked())
            packet.fld.diagnosticData[0] |= (1 << 0);
        else
            packet.fld.diagnosticData[0] &= ~(1 << 0);

        if(this->ui->checkBox_2->isChecked())
            packet.fld.diagnosticData[0] |= (1 << 1);
        else
            packet.fld.diagnosticData[0] &= ~(1 << 1);

        if(this->ui->checkBox_3->isChecked())
            packet.fld.diagnosticData[0] |= (1 << 2);
        else
            packet.fld.diagnosticData[0] &= ~(1 << 2);

        if(this->ui->checkBox_4->isChecked())
            packet.fld.diagnosticData[0] |= (1 << 3);
        else
            packet.fld.diagnosticData[0] &= ~(1 << 3);

        if(this->ui->checkBox_6->isChecked())
            packet.fld.diagnosticData[1] |= (1 << 0);
        else
            packet.fld.diagnosticData[1] &= ~(1 << 0);

        if(serverSocket->isOpen() && (serverSocket->state() == QAbstractSocket::ConnectedState))
        {
            serverSocket->write((char*)packet.byte, sizeof(packet));
        }
    }
}

void Form_IMSS::serverSlotDisconnected()
{
    serverSocket->close();
    this->ui->Panel_Connection->setText(tr("Связи нет"));
}

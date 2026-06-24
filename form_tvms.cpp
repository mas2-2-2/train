#include "form_tvms.h"
#include "ui_form_tvms.h"

static unsigned int crc32_table[256];
static unsigned int crc32r_table[256];

#define CRC32_POLY 0x04C11DB7
#define CRC32_POLY_R 0xEDB88320

static void crc32_init(void)
{
    int i, j;
    unsigned int c, cr;

    for (i = 0; i < 256; ++i)
    {
        cr = i;
        c = i << 24;
        for (j = 8; j > 0; --j)
        {
            c = c & 0x80000000 ? (c << 1) ^ CRC32_POLY : (c << 1);
            cr = cr & 0x00000001 ? (cr >> 1) ^ CRC32_POLY_R : (cr >> 1);
        }

        crc32_table[i] = c;
        crc32r_table[i] = cr;
    }
}

unsigned int crc32_byte(unsigned int init_crc, unsigned char *buf, int len)
{
    unsigned int v;
    unsigned int crc;
    crc = ~init_crc;
    while(len > 0)
    {
        v = *buf++;
        crc = ( crc >> 8 ) ^ crc32r_table[( crc ^ (v ) ) & 0xff];
        len --;
    }

    return ~crc;
}

Form_TVMS::Form_TVMS(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form_TVMS)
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

    crc32_init();

    packet.fld.m_sender = 0x5A;		// TVMS
    packet.fld.sessionNumber = 0x1122;
    packet.fld.packetNumber = 0;
    packet.fld.protocolNumber = 0x01;
    packet.fld.packetType = 0x01;		// пакет данных СТН
    packet.fld.errorCamera = 0x00;
    packet.fld.errorTVMS = 0x00;
    packet.fld.output1 = 0x00;
    packet.fld.output2 = 0x00;
    packet.fld.output3 = 0x00;
    packet.fld.reserv = 0x00;

    tcpServer = new QTcpServer(this);
    connect(tcpServer, SIGNAL(newConnection()), this, SLOT(tcpServerNewConnection()));
    tcpServer->listen(QHostAddress::Any, 50001);
}

Form_TVMS::~Form_TVMS()
{
    delete ui;
}

void Form_TVMS::keyPressEvent(QKeyEvent *pe)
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

void Form_TVMS::tcpServerNewConnection()
{
    serverSocket = tcpServer->nextPendingConnection();

    connect(serverSocket, SIGNAL(readyRead()), this, SLOT(serverSlotReadyRead()));
    connect(serverSocket, SIGNAL(disconnected()), this, SLOT(serverSlotDisconnected()));
}

void Form_TVMS::serverSlotReadyRead()
{
    int packetSize = serverSocket->bytesAvailable();
    if(packetSize > 0)
    {
        QByteArray buffer;
        buffer = serverSocket->readAll();

        packet.fld.errorTVMS = 0x00;
        packet.fld.errorCamera = 0x00;

        if(this->ui->radioButton_ready->isChecked())
            packet.fld.errorTVMS = 0x00;
        else
            packet.fld.errorTVMS = 0x01;

        if(this->ui->checkBox->isChecked())
            packet.fld.errorCamera |= (1 << 0);
        else
            packet.fld.errorCamera &= ~(1 << 0);

        if(this->ui->checkBox_2->isChecked())
            packet.fld.errorCamera |= (1 << 1);
        else
            packet.fld.errorCamera &= ~(1 << 1);

        if(this->ui->checkBox_3->isChecked())
            packet.fld.errorCamera |= (1 << 2);
        else
            packet.fld.errorCamera &= ~(1 << 2);

        if(this->ui->checkBox_4->isChecked())
            packet.fld.errorCamera |= (1 << 3);
        else
            packet.fld.errorCamera &= ~(1 << 3);

        packet.fld.CRC = crc32_byte(0x00, (unsigned char*)packet.byte, (sizeof(packet) - 4));

        if(serverSocket->isOpen() && (serverSocket->state() == QAbstractSocket::ConnectedState))
        {
            serverSocket->write((char*)packet.byte, sizeof(packet));
        }
    }
}

void Form_TVMS::serverSlotDisconnected()
{
    serverSocket->close();
    this->ui->Panel_Connection->setText(tr("Связи нет"));
}

#ifndef FORM_TVMS_H
#define FORM_TVMS_H

#include <QWidget>
#include <QScreen>
#include <QRect>
#include <QKeyEvent>
#include <QTcpServer>
#include <QTcpSocket>
#include <QByteArray>


namespace Ui {
class Form_TVMS;
}

#pragma pack(push,1)

typedef union
{
    struct
    {
        unsigned char m_sender;		// TVMS
        short int sessionNumber;
        short int packetNumber;
        short int protocolNumber;
        unsigned char packetType;		// пакет данных СТН
        unsigned char errorCamera;
        unsigned char errorTVMS;
        unsigned char output1;
        unsigned char output2;
        unsigned char output3;
        unsigned char reserv;
        unsigned int CRC;
    }fld;
    unsigned char byte[18];
}ToFHMCS_TVMS;

#pragma pack(pop)

class Form_TVMS : public QWidget
{
    Q_OBJECT

public:
    explicit Form_TVMS(QWidget *parent = 0);
    ~Form_TVMS();

private:
    Ui::Form_TVMS *ui;

    QTcpServer* tcpServer;
    QTcpSocket* serverSocket;

    ToFHMCS_TVMS packet;


protected:
    void keyPressEvent(QKeyEvent *pe);

private slots:
    void tcpServerNewConnection();
    void serverSlotReadyRead();
    void serverSlotDisconnected();
};

#endif // FORM_TVMS_H

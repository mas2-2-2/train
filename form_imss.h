#ifndef FORM_IMSS_H
#define FORM_IMSS_H

#include <QWidget>
#include <QScreen>
#include <QRect>
#include <QKeyEvent>
#include <QTcpServer>
#include <QTcpSocket>

#pragma pack(push,1)

typedef union
{
    struct
    {
        short int packetLenght;
        unsigned char m_sender;
        short int protocolNumber;
        unsigned char packetType;
        unsigned char stateIMSS;
        unsigned char diagnosticData[2];
    }fld;
    unsigned char byte[9];
}ToFHMCS_IMSS;

#pragma pack(pop)

namespace Ui {
class Form_IMSS;
}

class Form_IMSS : public QWidget
{
    Q_OBJECT

public:
    explicit Form_IMSS(QWidget *parent = 0);
    ~Form_IMSS();

private:
    Ui::Form_IMSS *ui;

    QTcpServer* tcpServer;
    QTcpSocket* serverSocket;

    ToFHMCS_IMSS packet;

protected:
    void keyPressEvent(QKeyEvent *pe);

private slots:
    void tcpServerNewConnection();
    void serverSlotReadyRead();
    void serverSlotDisconnected();
};

#endif // FORM_IMSS_H

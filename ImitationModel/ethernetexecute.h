#ifndef ETHERNETEXECUTE_H
#define ETHERNETEXECUTE_H

#include <QApplication>
#include <QDebug>
#include <QSettings>
#include <QDir>
#include <thread>
#include <mutex>
#include <pcap/pcap.h>
#include "Headers/csgustructs.h"

void initEthernet();
bool CSGUEthernetInit();
void BFUSethernetProcessing();
void TransmitProcessing(unsigned int transmitLength);
int checkCSGU();
uint16_t getCRC16(const uint8_t *data, int size);

#endif // ETHERNETEXECUTE_H

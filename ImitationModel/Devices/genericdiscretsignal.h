#ifndef GENERICDISCRETSIGNAL_H
#define GENERICDISCRETSIGNAL_H

#include <QObject>
#include "../imitmodelstructdef.h"

class genericDiscretSignal : public QObject
{
	Q_OBJECT

	public:
		explicit genericDiscretSignal(QObject *parent = nullptr, bool state = false);
		~genericDiscretSignal();

		bool setSettings(discSignalSettTemplate *sett);

		void setState(bool state) { selfState = state; }
		void setAlwaysUp(bool state) { isAlwaysUp = state; }
		void setAlwaysDown(bool state) { isAlwaysDown = state; }

		bool getCurrentState();
		discSignalStatusStruct getStatus();

	private:
		QString nameRus;
		QString nameEng;

		discSignalStatusStruct selfStatus;

		unsigned int id;

		bool selfState;
		bool isAlwaysUp;
		bool isAlwaysDown;

	signals:

	public slots:

	private slots:

};

#endif // GENERICDISCRETSIGNAL_H

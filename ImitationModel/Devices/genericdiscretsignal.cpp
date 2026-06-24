#include "genericdiscretsignal.h"

genericDiscretSignal::genericDiscretSignal(QObject *parent, bool state) :
	QObject(parent)
{
	nameRus = "";
	nameEng = "";
	isAlwaysUp = false;
	isAlwaysDown = false;
	selfState = state;
	selfStatus.tDevice = 0;
	selfStatus.numPin = 0;
	selfStatus.state = selfState;
}

genericDiscretSignal::~genericDiscretSignal()
{

}

bool genericDiscretSignal::setSettings(discSignalSettTemplate *sett)
{
	nameRus = sett->nameRus;
	nameEng = sett->nameEng;

	id = sett->sigID;
	selfStatus.id = id;
	selfStatus.tDevice = sett->typeDevice;
	selfStatus.numPin = sett->numberPin;

	if (sett->emulate)
	{
		if (sett->state == 1) { isAlwaysUp = 1; }
		if (sett->state == 0) { isAlwaysDown = 1; }
		selfState = sett->state;
	}
	else
	{
		selfState = sett->state;
	}

	return true;
}

bool genericDiscretSignal::getCurrentState()
{
	bool result = selfState;

	if (isAlwaysDown) result = false;
	if (isAlwaysUp) result = true;

	return result;
}

discSignalStatusStruct genericDiscretSignal::getStatus()
{
	selfStatus.state = getCurrentState();
	return selfStatus;
}

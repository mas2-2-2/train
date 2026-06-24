#include "trainerdlg.h"
#include <QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	trainerDlg w;
	w.show();

	return a.exec();
}

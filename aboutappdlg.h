#ifndef ABOUTAPPDLG_H
#define ABOUTAPPDLG_H

#include <QWidget>
#include <QScreen>
#include <QRect>
#include <QKeyEvent>

namespace Ui
{
	class AboutAppDlg;
}

class AboutAppDlg : public QWidget
{
	Q_OBJECT

	public:
		explicit AboutAppDlg(QWidget *parent = nullptr);
		~AboutAppDlg();

	private:
		Ui::AboutAppDlg *ui;

	protected:
		void keyPressEvent(QKeyEvent *pe);
};

#endif // ABOUTAPPDLG_H

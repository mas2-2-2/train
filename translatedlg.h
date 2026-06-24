#ifndef TRANSLATEDLG_H
#define TRANSLATEDLG_H

#include <QWidget>
#include <QSettings>
#include <QDir>

namespace Ui
{
	class translateDlg;
}

class translateDlg : public QWidget
{
	Q_OBJECT

	public:
		explicit translateDlg(QWidget *parent = nullptr);
		~translateDlg();

		void setLanguage(int lang);

	private:
		Ui::translateDlg *ui;
		int language;

	private slots:
		void rusBtnClick();
		void engBtnClick();
		void closeBtnClick();
		void okBtnClick();
};

#endif // TRANSLATEDLG_H

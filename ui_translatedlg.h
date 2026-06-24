/********************************************************************************
** Form generated from reading UI file 'translatedlg.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRANSLATEDLG_H
#define UI_TRANSLATEDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_translateDlg
{
public:
    QLabel *label;
    QPushButton *rusLangBtn;
    QPushButton *engLangBtn;
    QLabel *label_2;
    QPushButton *closeBtn;
    QPushButton *okBtn;

    void setupUi(QWidget *translateDlg)
    {
        if (translateDlg->objectName().isEmpty())
            translateDlg->setObjectName(QString::fromUtf8("translateDlg"));
        translateDlg->resize(418, 302);
        label = new QLabel(translateDlg);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(100, 10, 201, 20));
        rusLangBtn = new QPushButton(translateDlg);
        rusLangBtn->setObjectName(QString::fromUtf8("rusLangBtn"));
        rusLangBtn->setGeometry(QRect(40, 110, 121, 61));
        engLangBtn = new QPushButton(translateDlg);
        engLangBtn->setObjectName(QString::fromUtf8("engLangBtn"));
        engLangBtn->setGeometry(QRect(250, 110, 121, 61));
        label_2 = new QLabel(translateDlg);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(15, 40, 381, 20));
        closeBtn = new QPushButton(translateDlg);
        closeBtn->setObjectName(QString::fromUtf8("closeBtn"));
        closeBtn->setGeometry(QRect(40, 210, 121, 51));
        okBtn = new QPushButton(translateDlg);
        okBtn->setObjectName(QString::fromUtf8("okBtn"));
        okBtn->setGeometry(QRect(250, 210, 121, 51));

        retranslateUi(translateDlg);

        QMetaObject::connectSlotsByName(translateDlg);
    } // setupUi

    void retranslateUi(QWidget *translateDlg)
    {
        translateDlg->setWindowTitle(QCoreApplication::translate("translateDlg", "\320\244\320\276\321\200\320\274\320\260 \320\262\321\213\320\261\320\276\321\200\320\260 \321\217\320\267\321\213\320\272\320\260", nullptr));
        label->setText(QCoreApplication::translate("translateDlg", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\217\320\267\321\213\320\272 \320\277\321\200\320\270\320\273\320\276\320\266\320\265\320\275\320\270\321\217", nullptr));
        rusLangBtn->setText(QCoreApplication::translate("translateDlg", "\320\240\321\203\321\201\321\201\320\272\320\270\320\271", nullptr));
        engLangBtn->setText(QCoreApplication::translate("translateDlg", "\320\220\320\275\320\263\320\273\320\270\320\271\321\201\320\272\320\270\320\271", nullptr));
        label_2->setText(QCoreApplication::translate("translateDlg", "\320\257\320\267\321\213\320\272 \320\261\321\203\320\264\320\265\321\202 \320\270\320\267\320\274\320\265\320\275\321\221\320\275 \320\277\320\276\321\201\320\273\320\265 \320\277\320\265\321\200\320\265\320\267\320\260\320\263\321\200\321\203\320\267\320\272\320\270 \320\277\321\200\320\270\320\273\320\276\320\266\320\265\320\275\320\270\321\217", nullptr));
        closeBtn->setText(QCoreApplication::translate("translateDlg", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        okBtn->setText(QCoreApplication::translate("translateDlg", "\320\236\320\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class translateDlg: public Ui_translateDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRANSLATEDLG_H

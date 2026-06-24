/********************************************************************************
** Form generated from reading UI file 'aboutappdlg.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTAPPDLG_H
#define UI_ABOUTAPPDLG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AboutAppDlg
{
public:
    QTextEdit *aboutAppTxt;

    void setupUi(QWidget *AboutAppDlg)
    {
        if (AboutAppDlg->objectName().isEmpty())
            AboutAppDlg->setObjectName(QString::fromUtf8("AboutAppDlg"));
        AboutAppDlg->resize(561, 150);
        aboutAppTxt = new QTextEdit(AboutAppDlg);
        aboutAppTxt->setObjectName(QString::fromUtf8("aboutAppTxt"));
        aboutAppTxt->setGeometry(QRect(0, 0, 571, 151));
        aboutAppTxt->setReadOnly(true);

        retranslateUi(AboutAppDlg);

        QMetaObject::connectSlotsByName(AboutAppDlg);
    } // setupUi

    void retranslateUi(QWidget *AboutAppDlg)
    {
        AboutAppDlg->setWindowTitle(QCoreApplication::translate("AboutAppDlg", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        aboutAppTxt->setHtml(QCoreApplication::translate("AboutAppDlg", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Verdana'; font-size:10pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\237\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\275\321\213\320\265 \321\201\321\200\320\265\320\264\321\201\321\202\320\262\320\260 \321\202\321\200\320\265\320\275\320\260\320\266\321\221\321\200\320\260 \320\241\320\243\320"
                        "\234\320\237 RU.\320\234\320\222\320\242\320\241.5071207.001</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\237\320\276\321\200\321\217\320\264\320\272\320\276\320\262\321\213\320\271 \321\203\321\207\321\221\321\202\320\275\321\213\320\271 \320\275\320\276\320\274\320\265\321\200 AK14-001</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\240\320\260\320\267\321\200\320\260\320\261\320\276\321\202\321\207\320\270\320\272 \320\236\320\236\320\236 &quot;\320\235\320\230\320\230 \320\234\320\222\320\243\320\241&quot;, \320\263. \320\242\320\260\320\263\320\260\320\275\321\200\320\276\320\263, \320\277\320\265\321\200. \320\256\320\266\320\275\321\213\320\271, 29, \321\201\321\202\321\200. 1, \321\215\321\202. 2, \320\272\320\276\320\274. 6,</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent"
                        ":0; text-indent:0px;\">\321\202\320\265\320\273. +7(8634)36-03-76, e-mail: mail@niimvus.ru</p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutAppDlg: public Ui_AboutAppDlg {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTAPPDLG_H

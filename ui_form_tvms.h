/********************************************************************************
** Form generated from reading UI file 'form_tvms.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORM_TVMS_H
#define UI_FORM_TVMS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Form_TVMS
{
public:
    QRadioButton *radioButton_notReady;
    QFrame *line_2;
    QFrame *line;
    QLabel *label;
    QLabel *label_2;
    QCheckBox *checkBox_2;
    QCheckBox *checkBox;
    QCheckBox *checkBox_4;
    QLabel *Panel_Connection;
    QLabel *label_3;
    QRadioButton *radioButton_ready;
    QCheckBox *checkBox_3;

    void setupUi(QWidget *Form_TVMS)
    {
        if (Form_TVMS->objectName().isEmpty())
            Form_TVMS->setObjectName(QString::fromUtf8("Form_TVMS"));
        Form_TVMS->resize(487, 249);
        Form_TVMS->setMinimumSize(QSize(487, 249));
        Form_TVMS->setMaximumSize(QSize(488, 250));
        radioButton_notReady = new QRadioButton(Form_TVMS);
        radioButton_notReady->setObjectName(QString::fromUtf8("radioButton_notReady"));
        radioButton_notReady->setGeometry(QRect(250, 78, 211, 24));
        line_2 = new QFrame(Form_TVMS);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(20, 116, 441, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        line = new QFrame(Form_TVMS);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(20, 43, 441, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        label = new QLabel(Form_TVMS);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 16, 221, 18));
        label_2 = new QLabel(Form_TVMS);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(20, 63, 221, 18));
        checkBox_2 = new QCheckBox(Form_TVMS);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));
        checkBox_2->setGeometry(QRect(250, 163, 261, 23));
        checkBox = new QCheckBox(Form_TVMS);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));
        checkBox->setGeometry(QRect(250, 140, 261, 23));
        checkBox_4 = new QCheckBox(Form_TVMS);
        checkBox_4->setObjectName(QString::fromUtf8("checkBox_4"));
        checkBox_4->setGeometry(QRect(250, 208, 261, 23));
        Panel_Connection = new QLabel(Form_TVMS);
        Panel_Connection->setObjectName(QString::fromUtf8("Panel_Connection"));
        Panel_Connection->setGeometry(QRect(250, 13, 211, 25));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Panel_Connection->sizePolicy().hasHeightForWidth());
        Panel_Connection->setSizePolicy(sizePolicy);
        Panel_Connection->setMinimumSize(QSize(200, 25));
        QPalette palette;
        QBrush brush(QColor(0, 0, 0, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(255, 255, 255, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Base, brush1);
        QBrush brush2(QColor(255, 0, 255, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Window, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush2);
        QBrush brush3(QColor(128, 128, 128, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush3);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush2);
        Panel_Connection->setPalette(palette);
        QFont font;
        font.setBold(true);
        font.setWeight(75);
        Panel_Connection->setFont(font);
        Panel_Connection->setAutoFillBackground(false);
        Panel_Connection->setFrameShape(QFrame::Panel);
        Panel_Connection->setLineWidth(2);
        Panel_Connection->setAlignment(Qt::AlignCenter);
        label_3 = new QLabel(Form_TVMS);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(20, 143, 221, 18));
        radioButton_ready = new QRadioButton(Form_TVMS);
        radioButton_ready->setObjectName(QString::fromUtf8("radioButton_ready"));
        radioButton_ready->setGeometry(QRect(250, 58, 211, 24));
        radioButton_ready->setChecked(true);
        checkBox_3 = new QCheckBox(Form_TVMS);
        checkBox_3->setObjectName(QString::fromUtf8("checkBox_3"));
        checkBox_3->setGeometry(QRect(250, 185, 301, 23));

        retranslateUi(Form_TVMS);

        QMetaObject::connectSlotsByName(Form_TVMS);
    } // setupUi

    void retranslateUi(QWidget *Form_TVMS)
    {
        Form_TVMS->setWindowTitle(QCoreApplication::translate("Form_TVMS", "\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \320\241\320\242\320\235", nullptr));
        radioButton_notReady->setText(QCoreApplication::translate("Form_TVMS", "\320\236\320\261\320\276\321\200\321\203\320\264\320\276\320\262\320\260\320\275\320\270\320\265 \320\275\320\265 \320\263\320\276\321\202\320\276\320\262\320\276", nullptr));
        label->setText(QCoreApplication::translate("Form_TVMS", "\320\241\320\276\321\201\321\202\320\276\321\217\320\275\320\270\320\265 \321\201\320\262\321\217\320\267\320\270 \321\201 \320\237\320\224\320\243 \320\241\320\243\320\234\320\237:", nullptr));
        label_2->setText(QCoreApplication::translate("Form_TVMS", "\320\241\320\276\321\201\321\202\320\276\321\217\320\275\320\270\320\265 \320\241\320\242\320\235:", nullptr));
        checkBox_2->setText(QCoreApplication::translate("Form_TVMS", "\320\236\321\210\320\270\320\261\320\272\320\260 \320\272\320\260\320\274\320\265\321\200\321\213 1 \320\274\320\276\321\201\321\202\320\260 \320\234\320\237", nullptr));
        checkBox->setText(QCoreApplication::translate("Form_TVMS", "\320\236\321\210\320\270\320\261\320\272\320\260 \320\274\320\276\320\261\320\270\320\273\321\214\320\275\320\276\320\271 \320\272\320\260\320\274\320\265\321\200\321\213", nullptr));
        checkBox_4->setText(QCoreApplication::translate("Form_TVMS", "\320\236\321\210\320\270\320\261\320\272\320\260 \320\272\320\260\320\274\320\265\321\200\321\213 \320\241\320\242\320\241", nullptr));
        Panel_Connection->setText(QCoreApplication::translate("Form_TVMS", "\320\241\320\262\321\217\320\267\320\270 \320\275\320\265\321\202", nullptr));
        label_3->setText(QCoreApplication::translate("Form_TVMS", "\320\236\321\210\320\270\320\261\320\272\320\270 \320\241\320\242\320\235:", nullptr));
        radioButton_ready->setText(QCoreApplication::translate("Form_TVMS", "\320\236\320\261\320\276\321\200\321\203\320\264\320\276\320\262\320\260\320\275\320\270\320\265 \320\263\320\276\321\202\320\276\320\262\320\276", nullptr));
        checkBox_3->setText(QCoreApplication::translate("Form_TVMS", "\320\236\321\210\320\270\320\261\320\272\320\260 \320\272\320\260\320\274\320\265\321\200\321\213 2 \320\274\320\276\321\201\321\202\320\260 \320\234\320\237", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Form_TVMS: public Ui_Form_TVMS {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORM_TVMS_H

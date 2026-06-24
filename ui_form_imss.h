/********************************************************************************
** Form generated from reading UI file 'form_imss.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORM_IMSS_H
#define UI_FORM_IMSS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Form_IMSS
{
public:
    QLabel *label;
    QLabel *Panel_Connection;
    QLabel *label_2;
    QRadioButton *radioButton_ready;
    QRadioButton *radioButton_notReady;
    QRadioButton *radioButton_work;
    QLabel *label_3;
    QCheckBox *checkBox;
    QFrame *line;
    QFrame *line_2;
    QCheckBox *checkBox_2;
    QCheckBox *checkBox_3;
    QCheckBox *checkBox_4;
    QCheckBox *checkBox_6;

    void setupUi(QWidget *Form_IMSS)
    {
        if (Form_IMSS->objectName().isEmpty())
            Form_IMSS->setObjectName(QString::fromUtf8("Form_IMSS"));
        Form_IMSS->resize(553, 273);
        Form_IMSS->setMinimumSize(QSize(553, 273));
        Form_IMSS->setMaximumSize(QSize(554, 274));
        label = new QLabel(Form_IMSS);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 23, 221, 18));
        Panel_Connection = new QLabel(Form_IMSS);
        Panel_Connection->setObjectName(QString::fromUtf8("Panel_Connection"));
        Panel_Connection->setGeometry(QRect(250, 20, 211, 25));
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
        label_2 = new QLabel(Form_IMSS);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(20, 70, 221, 18));
        radioButton_ready = new QRadioButton(Form_IMSS);
        radioButton_ready->setObjectName(QString::fromUtf8("radioButton_ready"));
        radioButton_ready->setGeometry(QRect(250, 65, 211, 24));
        radioButton_ready->setChecked(true);
        radioButton_notReady = new QRadioButton(Form_IMSS);
        radioButton_notReady->setObjectName(QString::fromUtf8("radioButton_notReady"));
        radioButton_notReady->setGeometry(QRect(250, 85, 211, 24));
        radioButton_work = new QRadioButton(Form_IMSS);
        radioButton_work->setObjectName(QString::fromUtf8("radioButton_work"));
        radioButton_work->setGeometry(QRect(250, 105, 211, 24));
        label_3 = new QLabel(Form_IMSS);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(20, 150, 221, 18));
        checkBox = new QCheckBox(Form_IMSS);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));
        checkBox->setGeometry(QRect(250, 147, 261, 23));
        line = new QFrame(Form_IMSS);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(20, 50, 511, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        line_2 = new QFrame(Form_IMSS);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(20, 130, 511, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        checkBox_2 = new QCheckBox(Form_IMSS);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));
        checkBox_2->setGeometry(QRect(250, 170, 261, 23));
        checkBox_3 = new QCheckBox(Form_IMSS);
        checkBox_3->setObjectName(QString::fromUtf8("checkBox_3"));
        checkBox_3->setGeometry(QRect(250, 192, 301, 23));
        checkBox_4 = new QCheckBox(Form_IMSS);
        checkBox_4->setObjectName(QString::fromUtf8("checkBox_4"));
        checkBox_4->setGeometry(QRect(250, 215, 261, 23));
        checkBox_6 = new QCheckBox(Form_IMSS);
        checkBox_6->setObjectName(QString::fromUtf8("checkBox_6"));
        checkBox_6->setGeometry(QRect(250, 237, 351, 23));

        retranslateUi(Form_IMSS);

        QMetaObject::connectSlotsByName(Form_IMSS);
    } // setupUi

    void retranslateUi(QWidget *Form_IMSS)
    {
        Form_IMSS->setWindowTitle(QCoreApplication::translate("Form_IMSS", "\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \320\241\320\232\320\223\320\236", nullptr));
        label->setText(QCoreApplication::translate("Form_IMSS", "\320\241\320\276\321\201\321\202\320\276\321\217\320\275\320\270\320\265 \321\201\320\262\321\217\320\267\320\270 \321\201 \320\237\320\224\320\243 \320\241\320\243\320\234\320\237:", nullptr));
        Panel_Connection->setText(QCoreApplication::translate("Form_IMSS", "\320\241\320\262\321\217\320\267\320\270 \320\275\320\265\321\202", nullptr));
        label_2->setText(QCoreApplication::translate("Form_IMSS", "\320\241\320\276\321\201\321\202\320\276\321\217\320\275\320\270\320\265 \320\241\320\232\320\223\320\236:", nullptr));
        radioButton_ready->setText(QCoreApplication::translate("Form_IMSS", "\320\241\320\232\320\223\320\236 \320\263\320\276\321\202\320\276\320\262\320\260", nullptr));
        radioButton_notReady->setText(QCoreApplication::translate("Form_IMSS", "\320\241\320\232\320\223\320\236 \320\275\320\265 \320\263\320\276\321\202\320\276\320\262\320\260", nullptr));
        radioButton_work->setText(QCoreApplication::translate("Form_IMSS", "\320\240\320\260\320\261\320\276\321\202\320\260", nullptr));
        label_3->setText(QCoreApplication::translate("Form_IMSS", "\320\236\321\210\320\270\320\261\320\272\320\270 \320\241\320\232\320\223\320\236:", nullptr));
        checkBox->setText(QCoreApplication::translate("Form_IMSS", "\320\220\320\262\320\260\321\200\320\270\321\217 \320\276\320\261\320\276\321\200\321\203\320\264\320\276\320\262\320\260\320\275\320\270\321\217 \320\241\320\232\320\223\320\236", nullptr));
        checkBox_2->setText(QCoreApplication::translate("Form_IMSS", "\320\242\320\265\321\205\320\275\320\276\320\273\320\276\320\263\320\270\321\207\320\265\321\201\320\272\320\260\321\217 \320\260\320\262\320\260\321\200\320\270\321\217 \320\241\320\232\320\223\320\236", nullptr));
        checkBox_3->setText(QCoreApplication::translate("Form_IMSS", "\320\235\320\260\320\273\320\270\321\207\320\270\320\265 \320\262\320\276\320\264\321\213 \320\262 \320\277\321\200\320\276\320\261\320\276\320\276\321\202\320\261\320\276\321\200\320\275\320\276\320\271 \320\273\320\270\320\275\320\270\320\270", nullptr));
        checkBox_4->setText(QCoreApplication::translate("Form_IMSS", "\320\236\321\202\320\272\321\200\321\213\321\202\321\213 \320\264\320\262\320\265\321\200\320\270 \320\276\320\261\320\276\321\200\321\203\320\264\320\276\320\262\320\260\320\275\320\270\321\217", nullptr));
        checkBox_6->setText(QCoreApplication::translate("Form_IMSS", "\320\235\320\265 \320\262\321\213\320\261\321\200\320\260\320\275 \320\260\320\262\321\202\320\276\320\274\320\260\321\202\320\270\321\207\320\265\321\201\320\272\320\270\320\271 \321\200\320\265\320\266\320\270\320\274", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Form_IMSS: public Ui_Form_IMSS {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORM_IMSS_H

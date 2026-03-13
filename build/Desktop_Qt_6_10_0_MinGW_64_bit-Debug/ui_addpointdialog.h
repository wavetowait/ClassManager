/********************************************************************************
** Form generated from reading UI file 'addpointdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDPOINTDIALOG_H
#define UI_ADDPOINTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AddPointDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *titleLabel;
    QFormLayout *formLayout;
    QLabel *dateLabel;
    QDateEdit *dateEdit;
    QLabel *pointsLabel;
    QSpinBox *pointsSpinBox;
    QLabel *reasonLabel;
    QLineEdit *reasonLineEdit;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *buttonLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *okButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddPointDialog)
    {
        if (AddPointDialog->objectName().isEmpty())
            AddPointDialog->setObjectName("AddPointDialog");
        AddPointDialog->resize(400, 280);
        AddPointDialog->setMinimumSize(QSize(350, 250));
        AddPointDialog->setModal(true);
        verticalLayout = new QVBoxLayout(AddPointDialog);
        verticalLayout->setSpacing(15);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        titleLabel = new QLabel(AddPointDialog);
        titleLabel->setObjectName("titleLabel");
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        titleLabel->setFont(font);
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(titleLabel);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        formLayout->setHorizontalSpacing(15);
        formLayout->setVerticalSpacing(12);
        dateLabel = new QLabel(AddPointDialog);
        dateLabel->setObjectName("dateLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, dateLabel);

        dateEdit = new QDateEdit(AddPointDialog);
        dateEdit->setObjectName("dateEdit");
        dateEdit->setCalendarPopup(true);
        dateEdit->setMinimumSize(QSize(150, 0));

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, dateEdit);

        pointsLabel = new QLabel(AddPointDialog);
        pointsLabel->setObjectName("pointsLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, pointsLabel);

        pointsSpinBox = new QSpinBox(AddPointDialog);
        pointsSpinBox->setObjectName("pointsSpinBox");
        pointsSpinBox->setMinimumSize(QSize(150, 0));

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, pointsSpinBox);

        reasonLabel = new QLabel(AddPointDialog);
        reasonLabel->setObjectName("reasonLabel");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, reasonLabel);

        reasonLineEdit = new QLineEdit(AddPointDialog);
        reasonLineEdit->setObjectName("reasonLineEdit");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, reasonLineEdit);


        verticalLayout->addLayout(formLayout);

        verticalSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setSpacing(10);
        buttonLayout->setObjectName("buttonLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(horizontalSpacer);

        okButton = new QPushButton(AddPointDialog);
        okButton->setObjectName("okButton");
        okButton->setMinimumSize(QSize(80, 30));

        buttonLayout->addWidget(okButton);

        cancelButton = new QPushButton(AddPointDialog);
        cancelButton->setObjectName("cancelButton");
        cancelButton->setMinimumSize(QSize(80, 30));

        buttonLayout->addWidget(cancelButton);


        verticalLayout->addLayout(buttonLayout);


        retranslateUi(AddPointDialog);

        okButton->setDefault(true);


        QMetaObject::connectSlotsByName(AddPointDialog);
    } // setupUi

    void retranslateUi(QDialog *AddPointDialog)
    {
        AddPointDialog->setWindowTitle(QCoreApplication::translate("AddPointDialog", "\347\247\257\345\210\206\346\223\215\344\275\234", nullptr));
        titleLabel->setText(QCoreApplication::translate("AddPointDialog", "\347\247\257\345\210\206\346\223\215\344\275\234", nullptr));
        dateLabel->setText(QCoreApplication::translate("AddPointDialog", "\346\227\245  \346\234\237:", nullptr));
        dateEdit->setDisplayFormat(QCoreApplication::translate("AddPointDialog", "yyyy-MM-dd", nullptr));
        pointsLabel->setText(QCoreApplication::translate("AddPointDialog", "\345\210\206  \345\200\274:", nullptr));
        reasonLabel->setText(QCoreApplication::translate("AddPointDialog", "\345\216\237  \345\233\240:", nullptr));
        reasonLineEdit->setPlaceholderText(QCoreApplication::translate("AddPointDialog", "\350\257\267\350\276\223\345\205\245\347\247\257\345\210\206\345\217\230\345\212\250\347\232\204\345\216\237\345\233\240...", nullptr));
        okButton->setText(QCoreApplication::translate("AddPointDialog", "\347\241\256\345\256\232", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddPointDialog", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddPointDialog: public Ui_AddPointDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDPOINTDIALOG_H

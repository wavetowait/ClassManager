/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *buttonLayout;
    QFrame *leftButtonFrame;
    QHBoxLayout *leftButtonLayout;
    QPushButton *importCsvButton;
    QPushButton *exportCsvButton;
    QFrame *centerButtonFrame;
    QHBoxLayout *centerButtonLayout;
    QPushButton *addPointButton;
    QPushButton *subtractPointButton;
    QFrame *rightButtonFrame;
    QHBoxLayout *rightButtonLayout;
    QPushButton *exportLogButton;
    QPushButton *importLogButton;
    QPushButton *clearDataButton;
    QSpacerItem *horizontalSpacer;
    QGroupBox *studentGroupBox;
    QVBoxLayout *studentLayout;
    QTableView *studentTableView;
    QHBoxLayout *infoLayout;
    QLabel *selectedStudentLabel;
    QPushButton *showAllLogButton;
    QGroupBox *pointsLogGroupBox;
    QVBoxLayout *pointsLogLayout;
    QTableView *pointsLogTableView;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 700);
        MainWindow->setMinimumSize(QSize(800, 600));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(10);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(10, 10, 10, 10);
        buttonLayout = new QHBoxLayout();
        buttonLayout->setSpacing(10);
        buttonLayout->setObjectName("buttonLayout");
        leftButtonFrame = new QFrame(centralwidget);
        leftButtonFrame->setObjectName("leftButtonFrame");
        leftButtonFrame->setFrameShape(QFrame::StyledPanel);
        leftButtonFrame->setFrameShadow(QFrame::Raised);
        leftButtonLayout = new QHBoxLayout(leftButtonFrame);
        leftButtonLayout->setSpacing(10);
        leftButtonLayout->setObjectName("leftButtonLayout");
        leftButtonLayout->setContentsMargins(5, 5, 5, 5);
        importCsvButton = new QPushButton(leftButtonFrame);
        importCsvButton->setObjectName("importCsvButton");
        importCsvButton->setMinimumSize(QSize(100, 30));

        leftButtonLayout->addWidget(importCsvButton);

        exportCsvButton = new QPushButton(leftButtonFrame);
        exportCsvButton->setObjectName("exportCsvButton");
        exportCsvButton->setMinimumSize(QSize(100, 30));

        leftButtonLayout->addWidget(exportCsvButton);


        buttonLayout->addWidget(leftButtonFrame);

        centerButtonFrame = new QFrame(centralwidget);
        centerButtonFrame->setObjectName("centerButtonFrame");
        centerButtonFrame->setFrameShape(QFrame::StyledPanel);
        centerButtonFrame->setFrameShadow(QFrame::Raised);
        centerButtonLayout = new QHBoxLayout(centerButtonFrame);
        centerButtonLayout->setSpacing(10);
        centerButtonLayout->setObjectName("centerButtonLayout");
        centerButtonLayout->setContentsMargins(0, 0, 0, 0);
        addPointButton = new QPushButton(centerButtonFrame);
        addPointButton->setObjectName("addPointButton");
        addPointButton->setMinimumSize(QSize(80, 30));

        centerButtonLayout->addWidget(addPointButton);

        subtractPointButton = new QPushButton(centerButtonFrame);
        subtractPointButton->setObjectName("subtractPointButton");
        subtractPointButton->setMinimumSize(QSize(80, 30));

        centerButtonLayout->addWidget(subtractPointButton);


        buttonLayout->addWidget(centerButtonFrame);

        rightButtonFrame = new QFrame(centralwidget);
        rightButtonFrame->setObjectName("rightButtonFrame");
        rightButtonFrame->setFrameShape(QFrame::StyledPanel);
        rightButtonFrame->setFrameShadow(QFrame::Raised);
        rightButtonLayout = new QHBoxLayout(rightButtonFrame);
        rightButtonLayout->setSpacing(10);
        rightButtonLayout->setObjectName("rightButtonLayout");
        rightButtonLayout->setContentsMargins(0, 0, 0, 0);
        exportLogButton = new QPushButton(rightButtonFrame);
        exportLogButton->setObjectName("exportLogButton");
        exportLogButton->setMinimumSize(QSize(100, 30));

        rightButtonLayout->addWidget(exportLogButton);

        importLogButton = new QPushButton(rightButtonFrame);
        importLogButton->setObjectName("importLogButton");
        importLogButton->setMinimumSize(QSize(100, 30));

        rightButtonLayout->addWidget(importLogButton);

        clearDataButton = new QPushButton(rightButtonFrame);
        clearDataButton->setObjectName("clearDataButton");
        clearDataButton->setMinimumSize(QSize(100, 30));
        clearDataButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
" background-color: #dc3545;\n"
" color: white;\n"
"}\n"
"QPushButton:hover {\n"
" background-color: #c82333;\n"
"}"));

        rightButtonLayout->addWidget(clearDataButton);


        buttonLayout->addWidget(rightButtonFrame);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(horizontalSpacer);


        verticalLayout->addLayout(buttonLayout);

        studentGroupBox = new QGroupBox(centralwidget);
        studentGroupBox->setObjectName("studentGroupBox");
        studentLayout = new QVBoxLayout(studentGroupBox);
        studentLayout->setSpacing(5);
        studentLayout->setObjectName("studentLayout");
        studentLayout->setContentsMargins(5, 5, 5, 5);
        studentTableView = new QTableView(studentGroupBox);
        studentTableView->setObjectName("studentTableView");
        studentTableView->setAlternatingRowColors(true);
        studentTableView->setSelectionBehavior(QAbstractItemView::SelectRows);

        studentLayout->addWidget(studentTableView);


        verticalLayout->addWidget(studentGroupBox);

        infoLayout = new QHBoxLayout();
        infoLayout->setObjectName("infoLayout");
        selectedStudentLabel = new QLabel(centralwidget);
        selectedStudentLabel->setObjectName("selectedStudentLabel");
        selectedStudentLabel->setFrameShape(QFrame::Panel);
        selectedStudentLabel->setFrameShadow(QFrame::Sunken);
        selectedStudentLabel->setAlignment(Qt::AlignCenter);
        selectedStudentLabel->setMinimumSize(QSize(0, 25));

        infoLayout->addWidget(selectedStudentLabel);

        showAllLogButton = new QPushButton(centralwidget);
        showAllLogButton->setObjectName("showAllLogButton");
        showAllLogButton->setMinimumSize(QSize(130, 25));

        infoLayout->addWidget(showAllLogButton);


        verticalLayout->addLayout(infoLayout);

        pointsLogGroupBox = new QGroupBox(centralwidget);
        pointsLogGroupBox->setObjectName("pointsLogGroupBox");
        pointsLogGroupBox->setMinimumSize(QSize(0, 200));
        pointsLogLayout = new QVBoxLayout(pointsLogGroupBox);
        pointsLogLayout->setSpacing(5);
        pointsLogLayout->setObjectName("pointsLogLayout");
        pointsLogLayout->setContentsMargins(5, 5, 5, 5);
        pointsLogTableView = new QTableView(pointsLogGroupBox);
        pointsLogTableView->setObjectName("pointsLogTableView");
        pointsLogTableView->setAlternatingRowColors(true);
        pointsLogTableView->setSelectionBehavior(QAbstractItemView::SelectRows);

        pointsLogLayout->addWidget(pointsLogTableView);


        verticalLayout->addWidget(pointsLogGroupBox);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\347\217\255\347\272\247\345\255\246\347\224\237\347\247\257\345\210\206\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        importCsvButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\245 \345\257\274\345\205\245\345\255\246\347\224\237", nullptr));
#if QT_CONFIG(tooltip)
        importCsvButton->setToolTip(QCoreApplication::translate("MainWindow", "\344\273\216 CSV \346\226\207\344\273\266\345\257\274\345\205\245\345\255\246\347\224\237\345\220\215\345\215\225", nullptr));
#endif // QT_CONFIG(tooltip)
        exportCsvButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\244 \345\257\274\345\207\272\345\255\246\347\224\237", nullptr));
#if QT_CONFIG(tooltip)
        exportCsvButton->setToolTip(QCoreApplication::translate("MainWindow", "\345\257\274\345\207\272\345\275\223\345\211\215\345\255\246\347\224\237\347\247\257\345\210\206\345\210\260 CSV \346\226\207\344\273\266", nullptr));
#endif // QT_CONFIG(tooltip)
        addPointButton->setText(QCoreApplication::translate("MainWindow", "\342\236\225 \345\212\240\345\210\206", nullptr));
#if QT_CONFIG(tooltip)
        addPointButton->setToolTip(QCoreApplication::translate("MainWindow", "\344\270\272\351\200\211\344\270\255\345\255\246\347\224\237\345\212\240\345\210\206", nullptr));
#endif // QT_CONFIG(tooltip)
        subtractPointButton->setText(QCoreApplication::translate("MainWindow", "\342\236\226 \345\207\217\345\210\206", nullptr));
#if QT_CONFIG(tooltip)
        subtractPointButton->setToolTip(QCoreApplication::translate("MainWindow", "\345\257\271\351\200\211\344\270\255\345\255\246\347\224\237\345\207\217\345\210\206", nullptr));
#endif // QT_CONFIG(tooltip)
        exportLogButton->setText(QCoreApplication::translate("MainWindow", "\360\237\222\276 \345\244\207\344\273\275\350\256\260\345\275\225", nullptr));
#if QT_CONFIG(tooltip)
        exportLogButton->setToolTip(QCoreApplication::translate("MainWindow", "\345\257\274\345\207\272\346\211\200\346\234\211\347\247\257\345\210\206\345\217\230\345\212\250\350\256\260\345\275\225\345\210\260 CSV \346\226\207\344\273\266", nullptr));
#endif // QT_CONFIG(tooltip)
        importLogButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\202 \346\201\242\345\244\215\350\256\260\345\275\225", nullptr));
#if QT_CONFIG(tooltip)
        importLogButton->setToolTip(QCoreApplication::translate("MainWindow", "\344\273\216 CSV \346\226\207\344\273\266\345\257\274\345\205\245\347\247\257\345\210\206\345\217\230\345\212\250\350\256\260\345\275\225", nullptr));
#endif // QT_CONFIG(tooltip)
        clearDataButton->setText(QCoreApplication::translate("MainWindow", "\342\232\240\357\270\217 \346\270\205\347\251\272\346\225\260\346\215\256", nullptr));
#if QT_CONFIG(tooltip)
        clearDataButton->setToolTip(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272\346\211\200\346\234\211\345\255\246\347\224\237\345\222\214\347\247\257\345\210\206\350\256\260\345\275\225\357\274\214\346\201\242\345\244\215\345\210\235\345\247\213\347\212\266\346\200\201", nullptr));
#endif // QT_CONFIG(tooltip)
        studentGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\345\255\246\347\224\237\345\210\227\350\241\250", nullptr));
        selectedStudentLabel->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215\351\200\211\344\270\255\345\255\246\347\224\237\357\274\232\346\227\240", nullptr));
        showAllLogButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\213 \346\237\245\347\234\213\345\205\250\351\203\250\350\256\260\345\275\225", nullptr));
#if QT_CONFIG(tooltip)
        showAllLogButton->setToolTip(QCoreApplication::translate("MainWindow", "\346\230\276\347\244\272\346\211\200\346\234\211\345\255\246\347\224\237\347\232\204\347\247\257\345\210\206\345\217\230\345\212\250\350\256\260\345\275\225", nullptr));
#endif // QT_CONFIG(tooltip)
        pointsLogGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\347\247\257\345\210\206\345\217\230\345\212\250\350\256\260\345\275\225\357\274\210\345\217\263\351\224\256\345\210\240\351\231\244\357\274\211", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

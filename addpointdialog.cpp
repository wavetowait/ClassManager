#include "addpointdialog.h"
#include "ui_addpointdialog.h"

#include <QMessageBox>
#include <QDate>
#include <QCalendarWidget>

AddPointDialog::AddPointDialog(QWidget *parent, Mode mode)
    : QDialog(parent)
    , ui(new Ui::AddPointDialog)
    , m_mode(mode)
{
    ui->setupUi(this);
    
    initUI(mode);
}

AddPointDialog::~AddPointDialog()
{
    delete ui;
}

void AddPointDialog::initUI(Mode mode)
{
    // 设置窗口标题
    if (mode == AddMode) {
        setWindowTitle(tr("加分"));
        setWindowIcon(QIcon());
    } else {
        setWindowTitle(tr("减分"));
    }
    
    // 设置日期选择器默认为今天
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->setCalendarPopup(true);
    
    // 设置分数输入框
    ui->pointsSpinBox->setMinimum(1);
    ui->pointsSpinBox->setMaximum(1000);
    ui->pointsSpinBox->setValue(1);
    
    // 根据模式设置标签文本
    if (mode == AddMode) {
        ui->titleLabel->setText(tr("➕ 加分操作"));
        ui->pointsLabel->setText(tr("加分分值:"));
        ui->pointsSpinBox->setPrefix("+");
    } else {
        ui->titleLabel->setText(tr("➖ 减分操作"));
        ui->pointsLabel->setText(tr("减分分值:"));
        ui->pointsSpinBox->setPrefix("");
    }
    
    // 设置原因文本框提示
    ui->reasonLineEdit->setPlaceholderText(tr("请输入积分变动的原因..."));
    
    // 连接按钮信号
    connect(ui->okButton, &QPushButton::clicked, this, &AddPointDialog::onOkButtonClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &AddPointDialog::onCancelButtonClicked);
}

QDate AddPointDialog::getDate() const
{
    return ui->dateEdit->date();
}

int AddPointDialog::getPoints() const
{
    return ui->pointsSpinBox->value();
}

QString AddPointDialog::getReason() const
{
    return ui->reasonLineEdit->text().trimmed();
}

void AddPointDialog::onOkButtonClicked()
{
    // 验证原因是否填写
    QString reason = getReason();
    if (reason.isEmpty()) {
        QMessageBox::warning(this, tr("提示"),
                             tr("请输入积分变动的原因。"));
        ui->reasonLineEdit->setFocus();
        return;
    }
    
    // 验证日期是否有效
    QDate selectedDate = getDate();
    if (!selectedDate.isValid()) {
        QMessageBox::warning(this, tr("提示"),
                             tr("请选择有效的日期。"));
        return;
    }
    
    // 验证分数是否有效
    int points = getPoints();
    if (points <= 0) {
        QMessageBox::warning(this, tr("提示"),
                             tr("分数必须大于 0。"));
        return;
    }
    
    // 验证通过，接受对话框
    accept();
}

void AddPointDialog::onCancelButtonClicked()
{
    reject();
}

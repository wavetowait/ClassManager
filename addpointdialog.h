#ifndef ADDPOINTDIALOG_H
#define ADDPOINTDIALOG_H

#include <QDialog>
#include <QDate>

QT_BEGIN_NAMESPACE
namespace Ui { class AddPointDialog; }
QT_END_NAMESPACE

/**
 * @brief 加分/减分对话框类
 * 
 * 用于输入积分变动的日期、分数和原因。
 * 通过模式参数区分加分和减分操作。
 */
class AddPointDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief 对话框模式枚举
     */
    enum Mode {
        AddMode,       ///< 加分模式
        SubtractMode   ///< 减分模式
    };
    
    explicit AddPointDialog(QWidget *parent = nullptr, Mode mode = AddMode);
    ~AddPointDialog();
    
    /**
     * @brief 获取选择的日期
     * @return 日期
     */
    QDate getDate() const;
    
    /**
     * @brief 获取输入的分数
     * @return 分数（正数）
     */
    int getPoints() const;
    
    /**
     * @brief 获取输入的原因
     * @return 原因文本
     */
    QString getReason() const;

private slots:
    /**
     * @brief 验证输入并确定
     */
    void onOkButtonClicked();
    
    /**
     * @brief 取消操作
     */
    void onCancelButtonClicked();

private:
    /**
     * @brief 初始化界面
     * @param mode 对话框模式
     */
    void initUI(Mode mode);

private:
    Ui::AddPointDialog *ui;
    
    /// 对话框模式
    Mode m_mode;
};

#endif // ADDPOINTDIALOG_H

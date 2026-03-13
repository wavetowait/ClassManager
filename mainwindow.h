#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QItemSelectionModel>
#include <QItemSelection>
#include <QMap>
#include <QMenu>
#include <QPoint>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief 主窗口类
 * 
 * 负责显示学生列表、积分记录，以及处理导入导出、积分加减等操作。
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief 处理导入 CSV 文件
     */
    void onImportCsv();
    
    /**
     * @brief 处理导出 CSV 文件
     */
    void onExportCsv();
    
    /**
     * @brief 处理导出积分记录
     */
    void onExportLog();
    
    /**
     * @brief 处理导入积分记录
     */
    void onImportLog();
    
    /**
     * @brief 清空所有数据
     */
    void onClearData();

    /**
     * @brief 处理加分操作
     */
    void onAddPoints();
    
    /**
     * @brief 处理减分操作
     */
    void onSubtractPoints();
    
    /**
     * @brief 当学生列表选择变化时更新积分记录视图
     * @param selected 新选中的区域
     * @param deselected 之前选中的区域
     */
    void onStudentSelectionChanged(const QItemSelection &selected, const QItemSelection &deselected);
    
    /**
     * @brief 显示所有学生的积分记录
     */
    void onShowAllLog();
    
    /**
     * @brief 删除选中的积分记录
     * @param pos 鼠标点击位置
     */
    void onDeleteLogRecord(const QPoint &pos);

    /**
     * @brief 显示指定学生的积分记录
     * @param studentId 学生 ID
     */
    void showStudentLog(int studentId);
    
    /**
     * @brief 显示所有学生积分记录（内部函数）
     */
    void showAllStudentsLog();

private:
    /**
     * @brief 初始化界面组件
     */
    void initUI();
    
    /**
     * @brief 初始化数据模型
     */
    void initModels();
    
    /**
     * @brief 刷新学生列表模型
     */
    void refreshStudentModel();
    
    /**
     * @brief 刷新当前选中学生的积分记录
     * @param studentId 学生 ID
     */
    void refreshPointsLog(int studentId);
    
    /**
     * @brief 更新按钮状态
     */
    void updateButtonStates();
    
    /**
     * @brief 从 CSV 文件导入学生名单
     * @param filePath CSV 文件路径
     * @return 成功返回 true，失败返回 false
     */
    bool importStudentsFromCsv(const QString &filePath);
    
    /**
     * @brief 导出学生列表到 CSV 文件
     * @param filePath 输出文件路径
     * @return 成功返回 true，失败返回 false
     */
    bool exportStudentsToCsv(const QString &filePath);
    
    /**
     * @brief 导出积分记录到 CSV 文件
     * @param filePath 输出文件路径
     * @return 成功返回 true，失败返回 false
     */
    bool exportPointsLogToCsv(const QString &filePath);
    
    /**
     * @brief 从 CSV 文件导入积分记录
     * @param filePath CSV 文件路径
     * @return 成功返回 true，失败返回 false
     */
    bool importPointsLogFromCsv(const QString &filePath);
    
    /**
     * @brief 获取当前选中学生的 ID
     * @return 学生 ID，如果没有选中则返回 -1
     */
    int getCurrentStudentId() const;
    
    /**
     * @brief 获取当前选中学生的姓名
     * @return 学生姓名
     */
    QString getCurrentStudentName() const;

private:
    Ui::MainWindow *ui;
    
    /// 学生列表数据模型
    QSqlTableModel *m_studentModel;
    
    /// 积分记录数据模型
    QSqlQueryModel *m_pointsLogModel;
    
    /// 当前选中的学生 ID
    int m_currentStudentId;
};

#endif // MAINWINDOW_H

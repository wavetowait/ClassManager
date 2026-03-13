#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addpointdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QSqlRecord>
#include <QSqlError>
#include <QSqlQuery>
#include <QTextStream>
#include <QDate>
#include <QStandardPaths>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_studentModel(nullptr)
    , m_pointsLogModel(nullptr)
    , m_currentStudentId(-1)
{
    ui->setupUi(this);
    
    initUI();
    initModels();
    
    // 设置窗口标题
    setWindowTitle(tr("班级积分管理系统"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initUI()
{
    // 设置学生列表表格样式
    ui->studentTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->studentTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->studentTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->studentTableView->setAlternatingRowColors(true);
    ui->studentTableView->horizontalHeader()->setStretchLastSection(true);
    
    // 设置积分记录表格样式
    ui->pointsLogTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->pointsLogTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->pointsLogTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->pointsLogTableView->setAlternatingRowColors(true);
    ui->pointsLogTableView->horizontalHeader()->setStretchLastSection(true);
    // 启用右键菜单
    ui->pointsLogTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->pointsLogTableView, &QTableView::customContextMenuRequested,
            this, &MainWindow::onDeleteLogRecord);
    
    // 初始禁用积分操作按钮
    ui->addPointButton->setEnabled(false);
    ui->subtractPointButton->setEnabled(false);
    ui->exportCsvButton->setEnabled(false);

    // 连接其他信号槽（selectionChanged 在 initModels 中连接）
    connect(ui->importCsvButton, &QPushButton::clicked, this, &MainWindow::onImportCsv);
    connect(ui->exportCsvButton, &QPushButton::clicked, this, &MainWindow::onExportCsv);
    connect(ui->addPointButton, &QPushButton::clicked, this, &MainWindow::onAddPoints);
    connect(ui->subtractPointButton, &QPushButton::clicked, this, &MainWindow::onSubtractPoints);
    connect(ui->showAllLogButton, &QPushButton::clicked, this, &MainWindow::onShowAllLog);
    connect(ui->exportLogButton, &QPushButton::clicked, this, &MainWindow::onExportLog);
    connect(ui->importLogButton, &QPushButton::clicked, this, &MainWindow::onImportLog);
    connect(ui->clearDataButton, &QPushButton::clicked, this, &MainWindow::onClearData);
}

void MainWindow::initModels()
{
    // 初始化学生列表模型
    m_studentModel = new QSqlTableModel(this);
    m_studentModel->setTable("students");
    m_studentModel->setHeaderData(1, Qt::Horizontal, tr("学号"));
    m_studentModel->setHeaderData(2, Qt::Horizontal, tr("姓名"));
    m_studentModel->setHeaderData(3, Qt::Horizontal, tr("当前积分"));
    m_studentModel->select();

    // 隐藏 ID 列
    ui->studentTableView->setModel(m_studentModel);
    ui->studentTableView->hideColumn(0);
    
    // 设置列宽
    ui->studentTableView->setColumnWidth(1, 120);
    ui->studentTableView->setColumnWidth(2, 120);
    ui->studentTableView->setColumnWidth(3, 100);
    
    // 在设置模型后连接信号槽（确保 selectionModel 已创建）
    connect(ui->studentTableView->selectionModel(),
            &QItemSelectionModel::selectionChanged,
            this,
            &MainWindow::onStudentSelectionChanged);
    
    // 初始化积分记录模型
    m_pointsLogModel = new QSqlQueryModel(this);
    ui->pointsLogTableView->setModel(m_pointsLogModel);
}

void MainWindow::refreshStudentModel()
{
    m_studentModel->select();
    
    // 刷新后重新隐藏 ID 列
    ui->studentTableView->hideColumn(0);
}

void MainWindow::refreshPointsLog(int studentId)
{
    if (studentId <= 0) {
        // 显示所有学生的记录
        showAllStudentsLog();
        return;
    }

    // 查询该学生的积分记录，关联学生表获取姓名，按日期降序排列
    QString queryStr = R"(
        SELECT s.name AS "%1",
               p.date AS "%2",
               CASE WHEN p.change > 0 THEN '+' || p.change ELSE p.change END AS "%3",
               p.reason AS "%4",
               p.balance AS "%5"
        FROM points_log p
        INNER JOIN students s ON p.student_id = s.id
        WHERE p.student_id = %6
        ORDER BY p.date DESC, p.id DESC
    )";

    m_pointsLogModel->setQuery(queryStr.arg(tr("姓名")).arg(tr("日期")).arg(tr("变动分数")).arg(tr("原因")).arg(tr("变动后积分")).arg(studentId));

    // 设置列宽
    ui->pointsLogTableView->setColumnWidth(0, 100);
    ui->pointsLogTableView->setColumnWidth(1, 120);
    ui->pointsLogTableView->setColumnWidth(2, 100);
    ui->pointsLogTableView->setColumnWidth(3, 250);
    ui->pointsLogTableView->setColumnWidth(4, 100);
}

void MainWindow::showAllStudentsLog()
{
    // 查询所有学生的积分记录，关联学生表获取姓名，按日期降序排列
    QString queryStr = R"(
        SELECT s.name AS "%1",
               p.date AS "%2",
               CASE WHEN p.change > 0 THEN '+' || p.change ELSE p.change END AS "%3",
               p.reason AS "%4",
               p.balance AS "%5"
        FROM points_log p
        INNER JOIN students s ON p.student_id = s.id
        ORDER BY p.date DESC, p.id DESC
    )";

    m_pointsLogModel->setQuery(queryStr.arg(tr("姓名")).arg(tr("日期")).arg(tr("变动分数")).arg(tr("原因")).arg(tr("变动后积分")));

    // 设置列宽
    ui->pointsLogTableView->setColumnWidth(0, 100);
    ui->pointsLogTableView->setColumnWidth(1, 120);
    ui->pointsLogTableView->setColumnWidth(2, 100);
    ui->pointsLogTableView->setColumnWidth(3, 250);
    ui->pointsLogTableView->setColumnWidth(4, 100);
}

void MainWindow::onShowAllLog()
{
    showAllStudentsLog();
    ui->selectedStudentLabel->setText(tr("当前显示：所有学生的积分记录"));
}

void MainWindow::onDeleteLogRecord(const QPoint &pos)
{
    // 获取选中的行
    QModelIndexList selected = ui->pointsLogTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        // 如果没有选中，不显示菜单
        return;
    }

    // 创建右键菜单
    QMenu menu(this);
    QAction *deleteAction = menu.addAction(tr("🗑️ 删除选中记录"));

    // 显示菜单
    QAction *action = menu.exec(ui->pointsLogTableView->viewport()->mapToGlobal(pos));

    if (action == deleteAction) {
        // 用户选择了删除，显示确认对话框
        int ret = QMessageBox::question(this, tr("确认删除"),
                                        tr("确定要删除选中的积分记录吗？\n\n此操作将：\n1. 删除该条积分变动记录\n2. 重新计算该学生的积分"),
                                        QMessageBox::Yes | QMessageBox::No);

        if (ret != QMessageBox::Yes) {
            return;
        }

        // 获取记录信息
        int row = selected.first().row();
        QModelIndex dateIndex = m_pointsLogModel->index(row, 1);  // 第 1 列是日期
        QModelIndex nameIndex = m_pointsLogModel->index(row, 0);  // 第 0 列是姓名
        QModelIndex changeIndex = m_pointsLogModel->index(row, 2);  // 第 2 列是变动分数
        QModelIndex balanceIndex = m_pointsLogModel->index(row, 4);  // 第 4 列是变动后积分

        QString date = m_pointsLogModel->data(dateIndex).toString();
        QString studentName = m_pointsLogModel->data(nameIndex).toString();
        QString changeStr = m_pointsLogModel->data(changeIndex).toString();

        // 查找学生 ID
        QSqlQuery query;
        query.prepare("SELECT id FROM students WHERE name = ?");
        query.addBindValue(studentName);
        query.exec();
        if (!query.next()) {
            QMessageBox::warning(this, tr("错误"), tr("找不到学生：%1").arg(studentName));
            return;
        }
        int studentId = query.value(0).toInt();

        // 查找对应的记录 ID（可能有同一天多条记录，需要匹配变动分数）
        int change = changeStr.replace("+", "").toInt();
        QSqlQuery logQuery;
        logQuery.prepare("SELECT id FROM points_log WHERE student_id = ? AND date = ? AND change = ?");
        logQuery.addBindValue(studentId);
        logQuery.addBindValue(date);
        logQuery.addBindValue(change);
        logQuery.exec();

        if (!logQuery.next()) {
            QMessageBox::warning(this, tr("错误"), tr("找不到对应的积分记录"));
            return;
        }

        int logId = logQuery.value(0).toInt();

        // 删除记录
        QSqlQuery deleteQuery;
        deleteQuery.prepare("DELETE FROM points_log WHERE id = ?");
        deleteQuery.addBindValue(logId);

        if (!deleteQuery.exec()) {
            QMessageBox::critical(this, tr("错误"), tr("删除记录失败：%1").arg(deleteQuery.lastError().text()));
            return;
        }

        // 重新计算该学生的所有积分记录，按时间顺序重新计算余额
        QSqlQuery recalcQuery;
        recalcQuery.prepare("SELECT id, change FROM points_log WHERE student_id = ? ORDER BY date ASC, id ASC");
        recalcQuery.addBindValue(studentId);

        int newBalance = 0;
        if (recalcQuery.exec()) {
            while (recalcQuery.next()) {
                int id = recalcQuery.value(0).toInt();
                int changeVal = recalcQuery.value(1).toInt();
                newBalance += changeVal;

                // 更新每条记录的 balance 字段
                QSqlQuery updateBalanceQuery;
                updateBalanceQuery.prepare("UPDATE points_log SET balance = ? WHERE id = ?");
                updateBalanceQuery.addBindValue(newBalance);
                updateBalanceQuery.addBindValue(id);
                updateBalanceQuery.exec();
            }
        }

        // 更新学生表的积分
        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE students SET points = ? WHERE id = ?");
        updateQuery.addBindValue(newBalance);
        updateQuery.addBindValue(studentId);

        if (!updateQuery.exec()) {
            QMessageBox::critical(this, tr("错误"), tr("更新学生积分失败：%1").arg(updateQuery.lastError().text()));
            return;
        }

        // 刷新显示
        refreshStudentModel();

        // 如果当前选中的是该学生，刷新记录列表
        if (m_currentStudentId == studentId) {
            refreshPointsLog(studentId);
        } else {
            // 否则显示全部记录
            onShowAllLog();
        }

        QMessageBox::information(this, tr("成功"), tr("已成功删除 %1 的积分记录（%2）").arg(studentName).arg(changeStr));
    }
}

void MainWindow::showStudentLog(int studentId)
{
    refreshPointsLog(studentId);
}

void MainWindow::onClearData()
{
    // 第一次确认
    int ret = QMessageBox::warning(this, tr("⚠️ 警告 - 清空数据"),
                                    tr("此操作将清空所有数据，包括：\n\n"
                                       "• 所有学生信息\n"
                                       "• 所有积分变动记录\n\n"
                                       "清空后无法恢复，请确保已备份重要数据！\n\n"
                                       "确定要继续吗？"),
                                    QMessageBox::Yes | QMessageBox::No,
                                    QMessageBox::No);
    
    if (ret != QMessageBox::Yes) {
        return;
    }
    
    // 第二次确认（防止误操作）
    ret = QMessageBox::warning(this, tr("⚠️ 再次确认"),
                                tr("请再次确认是否要清空所有数据！\n\n"
                                   "点击'是'将清空所有数据并恢复初始状态。"),
                                QMessageBox::Yes | QMessageBox::No,
                                QMessageBox::No);
    
    if (ret != QMessageBox::Yes) {
        return;
    }
    
    // 执行清空操作
    QSqlDatabase::database().transaction();
    
    QSqlQuery query;
    
    // 清空积分记录表
    if (!query.exec("DELETE FROM points_log")) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, tr("错误"),
                              tr("清空积分记录失败：%1").arg(query.lastError().text()));
        return;
    }
    
    // 清空学生表
    if (!query.exec("DELETE FROM students")) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, tr("错误"),
                              tr("清空学生信息失败：%1").arg(query.lastError().text()));
        return;
    }
    
    // 提交事务
    if (!QSqlDatabase::database().commit()) {
        QMessageBox::critical(this, tr("错误"),
                              tr("提交事务失败：%1").arg(QSqlDatabase::database().lastError().text()));
        return;
    }
    
    // 刷新界面
    refreshStudentModel();
    m_pointsLogModel->clear();
    ui->selectedStudentLabel->setText(tr("当前选中学生：无"));
    m_currentStudentId = -1;
    updateButtonStates();
    
    QMessageBox::information(this, tr("完成"),
                              tr("所有数据已清空，系统已恢复初始状态。"));
}

void MainWindow::updateButtonStates()
{
    bool hasSelection = (m_currentStudentId > 0);
    ui->addPointButton->setEnabled(hasSelection);
    ui->subtractPointButton->setEnabled(hasSelection);
    ui->exportCsvButton->setEnabled(m_studentModel->rowCount() > 0);
}

int MainWindow::getCurrentStudentId() const
{
    if (m_currentStudentId > 0) {
        return m_currentStudentId;
    }
    
    QModelIndexList selected = ui->studentTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        return -1;
    }
    
    QModelIndex index = m_studentModel->index(selected.first().row(), 0);
    return m_studentModel->data(index, Qt::DisplayRole).toInt();
}

QString MainWindow::getCurrentStudentName() const
{
    QModelIndexList selected = ui->studentTableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        return QString();
    }

    // 第 2 列是姓名（第 0 列是 id，第 1 列是学号）
    QModelIndex index = m_studentModel->index(selected.first().row(), 2);
    return m_studentModel->data(index, Qt::DisplayRole).toString();
}

void MainWindow::onImportCsv()
{
    QString filePath = QFileDialog::getOpenFileName(this,
                                                     tr("导入学生名单"),
                                                     QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
                                                     tr("CSV 文件 (*.csv)"));
    if (filePath.isEmpty()) {
        return;
    }
    
    if (!importStudentsFromCsv(filePath)) {
        QMessageBox::warning(this, tr("导入失败"),
                             tr("导入学生名单时发生错误，请检查文件格式。"));
    } else {
        QMessageBox::information(this, tr("导入成功"),
                                 tr("学生名单已成功导入！"));
    }
}

void MainWindow::onExportCsv()
{
    QString filePath = QFileDialog::getSaveFileName(this,
                                                     tr("导出学生积分"),
                                                     QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/students_points.csv",
                                                     tr("CSV 文件 (*.csv)"));
    if (filePath.isEmpty()) {
        return;
    }

    if (!exportStudentsToCsv(filePath)) {
        QMessageBox::warning(this, tr("导出失败"),
                             tr("导出学生积分时发生错误。"));
    } else {
        QMessageBox::information(this, tr("导出成功"),
                                 tr("学生积分已成功导出到:\n%1").arg(filePath));
    }
}

void MainWindow::onExportLog()
{
    QString filePath = QFileDialog::getSaveFileName(this,
                                                     tr("备份积分记录"),
                                                     QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/points_log_backup.csv",
                                                     tr("CSV 文件 (*.csv)"));
    if (filePath.isEmpty()) {
        return;
    }

    if (!exportPointsLogToCsv(filePath)) {
        QMessageBox::warning(this, tr("导出失败"),
                             tr("导出积分记录时发生错误。"));
    } else {
        QMessageBox::information(this, tr("导出成功"),
                                 tr("积分记录已成功备份到:\n%1").arg(filePath));
    }
}

void MainWindow::onImportLog()
{
    QString filePath = QFileDialog::getOpenFileName(this,
                                                     tr("恢复积分记录"),
                                                     QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
                                                     tr("CSV 文件 (*.csv)"));
    if (filePath.isEmpty()) {
        return;
    }

    // 提示用户确认
    int ret = QMessageBox::warning(this, tr("警告"),
                         tr("导入积分记录将清空当前所有记录，是否继续？\n\n请确保已备份当前数据！"),
                         QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        if (!importPointsLogFromCsv(filePath)) {
            QMessageBox::warning(this, tr("导入失败"),
                                 tr("导入积分记录时发生错误，请检查文件格式。"));
        } else {
            QMessageBox::information(this, tr("导入成功"),
                                     tr("积分记录已成功恢复！"));
            // 刷新学生列表和积分记录显示
            refreshStudentModel();
            onShowAllLog();
        }
    }
}

void MainWindow::onAddPoints()
{
    int studentId = getCurrentStudentId();
    if (studentId <= 0) {
        QMessageBox::warning(this, tr("提示"),
                             tr("请先选择一个学生。"));
        return;
    }
    
    QString studentName = getCurrentStudentName();
    
    AddPointDialog dialog(this, AddPointDialog::AddMode);
    dialog.setWindowTitle(tr("加分 - %1").arg(studentName));
    
    if (dialog.exec() == QDialog::Accepted) {
        QDate date = dialog.getDate();
        int points = dialog.getPoints();
        QString reason = dialog.getReason();
        
        // 获取当前积分
        QSqlQuery query;
        query.prepare("SELECT points FROM students WHERE id = :id");
        query.bindValue(":id", studentId);
        
        if (!query.exec() || !query.next()) {
            QMessageBox::critical(this, tr("错误"),
                                  tr("无法获取学生当前积分。"));
            return;
        }
        
        int currentPoints = query.value(0).toInt();
        int newPoints = currentPoints + points;
        
        // 开启事务
        QSqlDatabase::database().transaction();
        
        // 更新学生积分
        query.prepare("UPDATE students SET points = :points WHERE id = :id");
        query.bindValue(":points", newPoints);
        query.bindValue(":id", studentId);
        
        if (!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this, tr("错误"),
                                  tr("更新积分失败：%1").arg(query.lastError().text()));
            return;
        }
        
        // 插入积分记录
        query.prepare("INSERT INTO points_log (student_id, date, change, reason, balance) "
                      "VALUES (:student_id, :date, :change, :reason, :balance)");
        query.bindValue(":student_id", studentId);
        query.bindValue(":date", date.toString("yyyy-MM-dd"));
        query.bindValue(":change", points);  // 加分用正数
        query.bindValue(":reason", reason);
        query.bindValue(":balance", newPoints);
        
        if (!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this, tr("错误"),
                                  tr("记录积分变动失败：%1").arg(query.lastError().text()));
            return;
        }
        
        // 提交事务
        if (!QSqlDatabase::database().commit()) {
            QMessageBox::critical(this, tr("错误"),
                                  tr("提交事务失败。"));
            return;
        }
        
        // 刷新显示
        refreshStudentModel();
        refreshPointsLog(studentId);
        
        QMessageBox::information(this, tr("成功"),
                                 tr("已成功为 %1 加上 %2 分！").arg(studentName).arg(points));
    }
}

void MainWindow::onSubtractPoints()
{
    int studentId = getCurrentStudentId();
    if (studentId <= 0) {
        QMessageBox::warning(this, tr("提示"),
                             tr("请先选择一个学生。"));
        return;
    }
    
    QString studentName = getCurrentStudentName();
    
    AddPointDialog dialog(this, AddPointDialog::SubtractMode);
    dialog.setWindowTitle(tr("减分 - %1").arg(studentName));
    
    if (dialog.exec() == QDialog::Accepted) {
        QDate date = dialog.getDate();
        int points = dialog.getPoints();
        QString reason = dialog.getReason();
        
        // 获取当前积分
        QSqlQuery query;
        query.prepare("SELECT points FROM students WHERE id = :id");
        query.bindValue(":id", studentId);
        
        if (!query.exec() || !query.next()) {
            QMessageBox::critical(this, tr("错误"),
                                  tr("无法获取学生当前积分。"));
            return;
        }
        
        int currentPoints = query.value(0).toInt();
        int newPoints = currentPoints - points;
        
        // 开启事务
        QSqlDatabase::database().transaction();
        
        // 更新学生积分
        query.prepare("UPDATE students SET points = :points WHERE id = :id");
        query.bindValue(":points", newPoints);
        query.bindValue(":id", studentId);
        
        if (!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this, tr("错误"),
                                  tr("更新积分失败：%1").arg(query.lastError().text()));
            return;
        }
        
        // 插入积分记录
        query.prepare("INSERT INTO points_log (student_id, date, change, reason, balance) "
                      "VALUES (:student_id, :date, :change, :reason, :balance)");
        query.bindValue(":student_id", studentId);
        query.bindValue(":date", date.toString("yyyy-MM-dd"));
        query.bindValue(":change", -points);  // 减分用负数
        query.bindValue(":reason", reason);
        query.bindValue(":balance", newPoints);
        
        if (!query.exec()) {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this, tr("错误"),
                                  tr("记录积分变动失败：%1").arg(query.lastError().text()));
            return;
        }
        
        // 提交事务
        if (!QSqlDatabase::database().commit()) {
            QMessageBox::critical(this, tr("错误"),
                                  tr("提交事务失败。"));
            return;
        }
        
        // 刷新显示
        refreshStudentModel();
        refreshPointsLog(studentId);
        
        QMessageBox::information(this, tr("成功"),
                                 tr("已成功对 %1 减去 %2 分！").arg(studentName).arg(points));
    }
}

void MainWindow::onStudentSelectionChanged(const QItemSelection &/*selected*/, const QItemSelection &/*deselected*/)
{
    QModelIndexList selected = ui->studentTableView->selectionModel()->selectedRows();
    
    if (!selected.isEmpty()) {
        QModelIndex index = m_studentModel->index(selected.first().row(), 0);
        m_currentStudentId = m_studentModel->data(index, Qt::DisplayRole).toInt();

        // 更新选中学生标签
        QString studentName = getCurrentStudentName();
        ui->selectedStudentLabel->setText(tr("当前选中学生：%1").arg(studentName));

        // 刷新积分记录
        refreshPointsLog(m_currentStudentId);
    } else {
        m_currentStudentId = -1;
        ui->selectedStudentLabel->setText(tr("当前选中学生：无"));
        m_pointsLogModel->clear();
    }

    updateButtonStates();
}

bool MainWindow::importStudentsFromCsv(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(nullptr, QObject::tr("错误"),
                              QObject::tr("无法打开文件：%1").arg(filePath));
        return false;
    }

    QTextStream in(&file);
    // 使用 GBK 编码读取（兼容中文 Windows 系统生成的 CSV 文件）
    //in.setCodec("GBK");

    QSqlDatabase::database().transaction();

    // 清空现有学生数据
    QSqlQuery deleteQuery;
    deleteQuery.exec("DELETE FROM students");

    int importCount = 0;
    int lineNum = 0;
    int skipCount = 0;
    bool hasPointsColumn = false;

    while (!in.atEnd()) {
        lineNum++;
        QString line = in.readLine().trimmed();

        // 跳过空行
        if (line.isEmpty()) {
            continue;
        }

        // 检查是否是表头行
        if (lineNum == 1 && (line.contains("学号") || line.contains("姓名") ||
                             line.contains("student_id") || line.contains("name"))) {
            // 检查是否包含"积分"列
            if (line.contains("积分") || line.contains("points")) {
                hasPointsColumn = true;
            }
            continue;
        }

        // 解析 CSV 行：学号，姓名，积分（可选）
        QStringList parts = line.split(',');
        if (parts.size() < 2) {
            skipCount++;
            qDebug() << "跳过格式不正确的行" << lineNum << ":" << line;
            continue;
        }

        QString studentId = parts.value(0).trimmed();
        QString name = parts.value(1).trimmed();
        int points = 0;

        // 如果有积分列，读取积分
        if (hasPointsColumn && parts.size() >= 3) {
            points = parts.value(2).trimmed().toInt();
        }

        // 学号或姓名为空则跳过
        if (studentId.isEmpty() || name.isEmpty()) {
            skipCount++;
            qDebug() << "跳过空字段的行" << lineNum;
            continue;
        }

        // 插入学生记录（使用 exec 直接执行，避免 prepare 参数绑定问题）
        QString sql = QString("INSERT INTO students (student_id, name, points) VALUES ('%1', '%2', %3)")
                          .arg(studentId.replace("'", "''"))
                          .arg(name.replace("'", "''"))
                          .arg(points);

        QSqlQuery insertQuery;
        if (insertQuery.exec(sql)) {
            importCount++;
        } else {
            qDebug() << "插入失败行" << lineNum << ":" << insertQuery.lastError().text() << "SQL:" << sql;
            skipCount++;
        }
    }

    file.close();

    if (!QSqlDatabase::database().commit()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                              QObject::tr("提交事务失败：%1").arg(QSqlDatabase::database().lastError().text()));
        return false;
    }

    // 刷新学生列表
    refreshStudentModel();

    qDebug() << "成功导入" << importCount << "名学生，跳过" << skipCount << "行，积分列:" << (hasPointsColumn ? "有" : "无");

    // 更新积分变动记录
    showAllStudentsLog();
    return true;
}

bool MainWindow::exportStudentsToCsv(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    //out.setCodec("UTF-8");

    // 写入表头
    out << "学号，姓名，当前积分\n";

    // 写入数据
    for (int row = 0; row < m_studentModel->rowCount(); ++row) {
        QString studentId = m_studentModel->data(m_studentModel->index(row, 1)).toString();
        QString name = m_studentModel->data(m_studentModel->index(row, 2)).toString();
        QString points = m_studentModel->data(m_studentModel->index(row, 3)).toString();

        // 处理可能包含逗号的字段（简单处理，用引号包裹）
        if (studentId.contains(',') || studentId.contains('"')) {
            studentId = "\"" + studentId.replace("\"", "\"\"") + "\"";
        }
        if (name.contains(',') || name.contains('"')) {
            name = "\"" + name.replace("\"", "\"\"") + "\"";
        }

        out << studentId << "," << name << "," << points << "\n";
    }

    file.close();
    return true;
}

bool MainWindow::exportPointsLogToCsv(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    // 使用 GBK 编码（兼容中文 Windows 系统）
    //out.setCodec("GBK");

    // 写入表头
    out << "学号，姓名，日期，变动分数，原因，变动后积分\n";

    // 查询所有积分记录，关联学生表获取学号和姓名
    QSqlQuery query;
    query.exec(R"(
        SELECT s.student_id, s.name, p.date, p.change, p.reason, p.balance
        FROM points_log p
        INNER JOIN students s ON p.student_id = s.id
        ORDER BY p.date DESC, p.id DESC
    )");

    // 写入数据
    while (query.next()) {
        QString studentId = query.value(0).toString();
        QString name = query.value(1).toString();
        QString date = query.value(2).toString();
        QString change = query.value(3).toString();
        QString reason = query.value(4).toString();
        QString balance = query.value(5).toString();

        // 处理可能包含逗号的字段（用引号包裹）
        if (studentId.contains(',') || studentId.contains('"')) {
            studentId = "\"" + studentId.replace("\"", "\"\"") + "\"";
        }
        if (name.contains(',') || name.contains('"')) {
            name = "\"" + name.replace("\"", "\"\"") + "\"";
        }
        if (reason.contains(',') || reason.contains('"')) {
            reason = "\"" + reason.replace("\"", "\"\"") + "\"";
        }

        out << studentId << "," << name << "," << date << "," << change << "," << reason << "," << balance << "\n";
    }

    file.close();
    return true;
}

bool MainWindow::importPointsLogFromCsv(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(nullptr, QObject::tr("错误"),
                              QObject::tr("无法打开文件：%1").arg(filePath));
        return false;
    }

    QTextStream in(&file);
    // 使用 GBK 编码读取（兼容中文 Windows 系统生成的 CSV 文件）
    //in.setCodec("GBK");

    QSqlDatabase::database().transaction();

    // 清空现有积分记录
    QSqlQuery deleteQuery;
    deleteQuery.exec("DELETE FROM points_log");

    int importCount = 0;
    int lineNum = 0;
    int skipCount = 0;

    // 构建学号到学生 ID 的映射
    QMap<QString, int> studentIdMap;
    QSqlQuery query("SELECT id, student_id FROM students");
    while (query.next()) {
        studentIdMap[query.value(1).toString()] = query.value(0).toInt();
    }

    // 记录每个学生的最新积分（用于最后更新学生表）
    QMap<int, int> studentPointsMap;

    while (!in.atEnd()) {
        lineNum++;
        QString line = in.readLine().trimmed();

        // 跳过空行
        if (line.isEmpty()) {
            continue;
        }

        // 跳过表头（如果第一行包含"学号"或"姓名"）
        if (lineNum == 1 && (line.contains("学号") || line.contains("姓名") ||
                             line.contains("student_id") || line.contains("name"))) {
            continue;
        }

        // 解析 CSV 行：学号，姓名，日期，变动分数，原因，变动后积分
        QStringList parts = line.split(',');
        if (parts.size() < 6) {
            skipCount++;
            qDebug() << "跳过格式不正确的行" << lineNum << ":" << line;
            continue;
        }

        QString studentIdStr = parts.value(0).trimmed();
        QString name = parts.value(1).trimmed();
        QString date = parts.value(2).trimmed();
        QString changeStr = parts.value(3).trimmed();
        QString reason = parts.value(4).trimmed();
        QString balanceStr = parts.value(5).trimmed();

        // 查找学生 ID
        if (!studentIdMap.contains(studentIdStr)) {
            skipCount++;
            qDebug() << "跳过找不到的学生" << lineNum << ":" << studentIdStr;
            continue;
        }

        int studentDbId = studentIdMap[studentIdStr];
        int change = changeStr.toInt();
        int balance = balanceStr.toInt();

        // 插入积分记录
        QString sql = QString("INSERT INTO points_log (student_id, date, change, reason, balance) "
                              "VALUES (%1, '%2', %3, '%4', %5)")
                          .arg(studentDbId)
                          .arg(date.replace("'", "''"))
                          .arg(change)
                          .arg(reason.replace("'", "''"))
                          .arg(balance);

        QSqlQuery insertQuery;
        if (insertQuery.exec(sql)) {
            importCount++;
            // 记录该学生的最新积分（后面的记录会覆盖前面的）
            studentPointsMap[studentDbId] = balance;
        } else {
            qDebug() << "插入失败行" << lineNum << ":" << insertQuery.lastError().text() << "SQL:" << sql;
            skipCount++;
        }
    }

    file.close();

    // 更新每个学生的积分（在事务内）
    foreach (int studentDbId, studentPointsMap.keys()) {
        int points = studentPointsMap[studentDbId];
        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE students SET points = ? WHERE id = ?");
        updateQuery.addBindValue(points);
        updateQuery.addBindValue(studentDbId);
        if (!updateQuery.exec()) {
            qDebug() << "更新学生积分失败:" << updateQuery.lastError().text();
        }
    }

    if (!QSqlDatabase::database().commit()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                              QObject::tr("提交事务失败：%1").arg(QSqlDatabase::database().lastError().text()));
        return false;
    }

    qDebug() << "成功导入" << importCount << "条积分记录，跳过" << skipCount << "行，已更新" << studentPointsMap.size() << "名学生的积分";
    return true;
}

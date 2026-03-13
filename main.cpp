/**
 * @file main.cpp
 * @brief 班级学生积分管理系统 - 程序入口
 * 
 * 负责初始化数据库连接、创建数据表（如果不存在），并显示主窗口。
 */

#include <QApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDir>
#include <QDebug>
#include <QFile>

#include "mainwindow.h"

/**
 * @brief 初始化数据库连接并创建必要的表
 * @return 成功返回 true，失败返回 false
 */
bool initDatabase()
{
    // 创建数据库连接，数据库文件保存在程序运行目录
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    QString dbPath = QDir::currentPath() + "/class_points.db";
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                              QObject::tr("无法打开数据库文件:\n%1\n\n错误信息：%2")
                              .arg(dbPath, db.lastError().text()));
        return false;
    }

    // 检查表结构是否需要升级（旧版有 class 列，新版有 student_id 列）
    QSqlQuery checkQuery("PRAGMA table_info(students)");
    bool hasClassColumn = false;
    bool hasStudentIdColumn = false;
    bool hasPointsColumn = false;
    
    while (checkQuery.next()) {
        QString columnName = checkQuery.value(1).toString();
        if (columnName == "class") {
            hasClassColumn = true;
        }
        if (columnName == "student_id") {
            hasStudentIdColumn = true;
        }
        if (columnName == "points") {
            hasPointsColumn = true;
        }
    }
    
    // 如果是旧版表结构（有 class 列但没有 student_id 列），删除重建
    if (hasClassColumn && !hasStudentIdColumn) {
        qDebug() << "检测到旧版数据库结构，正在升级...";
        db.close();
        
        // 删除旧数据库文件
        QFile::remove(dbPath);
        
        // 重新打开数据库
        if (!db.open()) {
            QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                                  QObject::tr("无法打开数据库文件:\n%1\n\n错误信息：%2")
                                  .arg(dbPath, db.lastError().text()));
            return false;
        }
        qDebug() << "已删除旧数据库文件，将创建新结构";
    }
    // 如果没有 points 列，也删除重建（确保支持导入积分）
    else if (!hasPointsColumn) {
        qDebug() << "检测到数据库缺少 points 列，正在重建...";
        db.close();
        QFile::remove(dbPath);
        if (!db.open()) {
            QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                                  QObject::tr("无法打开数据库文件:\n%1\n\n错误信息：%2")
                                  .arg(dbPath, db.lastError().text()));
            return false;
        }
        qDebug() << "已删除旧数据库文件，将创建新结构";
    }

    // 创建 students 表
    QString createStudentsTable = R"(
        CREATE TABLE IF NOT EXISTS students (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            student_id TEXT NOT NULL,
            name TEXT NOT NULL,
            points INTEGER DEFAULT 0
        )
    )";

    QSqlQuery query;
    if (!query.exec(createStudentsTable)) {
        QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                              QObject::tr("创建 students 表失败:\n%1").arg(query.lastError().text()));
        return false;
    }

    // 创建 points_log 表
    QString createPointsLogTable = R"(
        CREATE TABLE IF NOT EXISTS points_log (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            student_id INTEGER NOT NULL,
            date TEXT NOT NULL,
            change INTEGER NOT NULL,
            reason TEXT,
            balance INTEGER,
            FOREIGN KEY(student_id) REFERENCES students(id)
        )
    )";

    if (!query.exec(createPointsLogTable)) {
        QMessageBox::critical(nullptr, QObject::tr("数据库错误"),
                              QObject::tr("创建 points_log 表失败:\n%1").arg(query.lastError().text()));
        return false;
    }

    qDebug() << "数据库初始化成功，数据库文件:" << dbPath;
    return true;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    app.setApplicationName(QObject::tr("班级学生积分管理系统"));
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("ClassManager");
    
    // 初始化数据库
    if (!initDatabase()) {
        return -1;
    }

    // 设置应用程序图标
    app.setWindowIcon(QIcon(":/icon.png"));

    // 创建并显示主窗口
    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}

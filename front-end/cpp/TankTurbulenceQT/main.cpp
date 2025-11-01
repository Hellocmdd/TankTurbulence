#include <QApplication>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include "mainwindow.h"
// 日志函数
void logMessage(const QString& message) {
  QFile file("crash.log");
  if (file.open(QIODevice::Append | QIODevice::Text)) {
    QTextStream out(&file);
    out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << " - " << message << "\n";
    file.close();
  }
}

int main(int argc, char *argv[]) {
  try {
    logMessage("程序启动");
    QApplication a(argc, argv);
    // 设置应用程序样式（可选）
    QApplication::setStyle("Fusion");

    // 创建主窗口
    MainWindow w;
    w.setWindowTitle("坦克对战游戏");
    w.setMinimumSize(800, 600);  // 设置最小窗口尺寸
    w.show();
    return a.exec();

    int result = a.exec();
    logMessage(QString("程序正常退出，返回码: %1").arg(result));
    return result;
  } catch (const std::exception& e) {
    QString error = QString("标准异常: %1").arg(e.what());
    logMessage(error);
    QMessageBox::critical(nullptr, "错误", error);
    return 1;
  } catch (...) {
    QString error = "未知异常";
    logMessage(error);
    QMessageBox::critical(nullptr, "错误", error);
    return 1;
  }
}

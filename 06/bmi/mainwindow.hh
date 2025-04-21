#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QLineEdit>
#include <QLabel>
#include <QTextBrowser>
#include <QPushButton>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

private:
    void calculateBMI();
};
#endif // MAINWINDOW_HH

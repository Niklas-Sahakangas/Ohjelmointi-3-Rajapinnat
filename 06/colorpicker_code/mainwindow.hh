#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QSlider>
#include <QSpinBox>
#include <QLabel>
#include <QGridLayout>

constexpr int RGB_VALUE_MAX = 255;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void onColorChanged();

private:

    const int RGB_VALUE_MAX = 255;

    QSlider* redSlider_;
    QSlider* greenSlider_;
    QSlider* blueSlider_;


    QSpinBox* spinBoxRed_;
    QSpinBox* spinBoxGreen_;
    QSpinBox* spinBoxBlue_;

    QLabel* colorLabel_;

    void intialize_layout();

};
#endif // MAINWINDOW_HH

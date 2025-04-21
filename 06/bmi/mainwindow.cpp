#include "mainwindow.hh"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->countButton, &QPushButton::clicked, this, &MainWindow::calculateBMI);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::calculateBMI()
{
    // Tarkista, että syötteet ovat kelvollisia
    bool weightOk, heightOk;
    float weight = ui->weightLineEdit->text().toFloat(&weightOk);
    float height = ui->heightLineEdit->text().toFloat(&heightOk) / 100; // cm -> m
    if (!weightOk || !heightOk || height == 0) {
        ui->resultLabel->setText("Cannot count");
        ui->infoTextBrowser->setText("");
        return;
    }

    // Laske BMI
    float bmi = weight / (height * height);
    ui->resultLabel->setText(QString::number(bmi));

    // Näytä tulkinta
    QString info;
    if (bmi < 18.5) {
        info = "Underweight";
    } else if (bmi < 25) {
        info = "Normal range";
    } else {
        info = "Overweight";
    }
    ui->infoTextBrowser->setText(info);
}


#include "mainwindow.hh"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    seconds_(0),
    minutes_(0)
{
    ui->setupUi(this);
    // Aseta aluksi nollat näyttöön
    ui->lcdNumberMin->display(minutes_);
    ui->lcdNumberSec->display(seconds_);

    // Aseta timeri tikittämään sekunnin välein
    timer_ = new QTimer(this);
    timer_->setInterval(1000); // 1000 millisekuntia = 1 sekunti

    connect(timer_, &QTimer::timeout, this, &MainWindow::updateTimer);
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::startTimer);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::stopTimer);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::resetTimer);
    connect(ui->closeButton, &QPushButton::clicked, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::startTimer()
{
    if (!timer_->isActive()) {
        timer_->start();
    }
}

void MainWindow::stopTimer()
{
    if (timer_->isActive()) {
        timer_->stop();
    }
}

void MainWindow::resetTimer()
{
    minutes_ = 0;
    seconds_ = 0;
    ui->lcdNumberMin->display(minutes_);
    ui->lcdNumberSec->display(seconds_);
}

void MainWindow::updateTimer()
{
    ++seconds_;
    if (seconds_ >= 60) {
        seconds_ = 0;
        ++minutes_;
    }
    ui->lcdNumberMin->display(minutes_);
    ui->lcdNumberSec->display(seconds_);
}

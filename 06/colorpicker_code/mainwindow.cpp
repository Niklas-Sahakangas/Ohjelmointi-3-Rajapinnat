#include "mainwindow.hh"
#include <QDebug>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent)
{
    intialize_layout();
    onColorChanged();
}

MainWindow::~MainWindow()
{
}

void MainWindow::onColorChanged()
{
    QColor selectedColor(redSlider_->value(),
                         greenSlider_->value(),
                         blueSlider_->value());
    QPixmap colorMap(64, 64);
    colorMap.fill(selectedColor);
    colorLabel_->setPixmap(colorMap);
}

void MainWindow::intialize_layout()
{
    QWidget* central = new  QWidget(this);
    QGridLayout* gLayout = new QGridLayout(central);

    gLayout->addWidget(new QLabel("red:", this), 0 ,0 );

    redSlider_ = new QSlider(Qt::Horizontal,this);
    redSlider_->setObjectName("horizontalSliderRed");
    redSlider_->setRange(0, RGB_VALUE_MAX);
    gLayout->addWidget(redSlider_, 0, 1);

    colorLabel_ = new QLabel (this);
    gLayout->addWidget(colorLabel_, 0, 4);

    connect(redSlider_, &QSlider::valueChanged,
            this, &MainWindow::onColorChanged);

    greenSlider_ = new QSlider(Qt::Horizontal, this);
    blueSlider_ = new QSlider(Qt::Horizontal, this);
    gLayout->addWidget(new QLabel("green:", this), 1 ,0 );
    gLayout->addWidget(greenSlider_, 1, 1);
    greenSlider_->setRange(0, RGB_VALUE_MAX);
    greenSlider_->setObjectName("horizontalSliderGreen");

    gLayout->addWidget(new QLabel("blue:", this), 2 ,0 );
    gLayout->addWidget(blueSlider_, 2, 1);
    blueSlider_->setRange(0, RGB_VALUE_MAX);
    blueSlider_->setObjectName("horizontalSliderBlue");

    connect(greenSlider_, &QSlider::valueChanged, this, &MainWindow::onColorChanged);
    connect(blueSlider_, &QSlider::valueChanged, this, &MainWindow::onColorChanged);

    setCentralWidget(central);
}




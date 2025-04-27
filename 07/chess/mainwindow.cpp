#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // Create central widget and layout
    centralWidget_ = new QWidget(this);
    layout_ = new QGridLayout(centralWidget_);

    // Alustetaan shakkilauta
    ChessBoard();

    setCentralWidget(centralWidget_);

}
void MainWindow::ChessBoard()
{
    // Clear existing squares if any
    for (auto square : boardSquares_) {
        delete square;
    }
    boardSquares_.clear();

    // Create 8x8 grid of squares
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            QLabel* square = new QLabel(this);
            square->setFixedSize(60, 60); // muutetaan neliön koko 60x60
            square->setAlignment(Qt::AlignCenter);

            // Asetetaan väri jokaiselle ruudulle
            QString squareColor = ((x + y) % 2) == 0 ? "bl" : "wt";

            // Asetetaan jokaiseen neliöön tietty kuva
            QPixmap pixmap;
            pixmap.load(QString(":pieces/empty-%1.png").arg(squareColor));
            square->setPixmap(pixmap);
            square->setScaledContents(true);

            layout_->addWidget(square, y, x);
            boardSquares_.push_back(square);
        }
    }
}

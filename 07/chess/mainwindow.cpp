#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // Create central widget and layout
    centralWidget_ = new QWidget(this);
    layout_ = new QGridLayout(centralWidget_);

    // Alustetaan shakkilauta
    ChessBoard();
    initializePieces();
    drawPieces();

    setCentralWidget(centralWidget_);

}
void MainWindow::ChessBoard()
{
    // Tehdään 8x8 pelilauta
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            QLabel* square = new QLabel(this);
            square->setFixedSize(60, 60); // muutetaan neliön koko 60x60
            square->setAlignment(Qt::AlignCenter);

            // Asetetaan väri jokaiselle ruudulle
            QString squareColor = ((x + y) % 2) == 0 ? "bl" : "wt";

            //
            QPixmap pixmap;
            pixmap.load(QString(":pieces/empty-%1.png").arg(squareColor));
            square->setPixmap(pixmap);
            square->setScaledContents(true);

            layout_->addWidget(square, y, x);
            boardSquares_.push_back(square);
        }
    }
}
void MainWindow::initializePieces()
{
    piecePositions_.clear();

    // Ylin rivi
    piecePositions_[0] = {
        {0, {"rook", "white"}},
        {1, {"knight", "white"}},
        {2, {"bishop", "white"}},
        {3, {"queen", "white"}},
        {4, {"king", "white"}},
        {5, {"bishop", "white"}},
        {6, {"knight", "white"}},
        {7, {"rook", "white"}}
    };

    // Mustat sotilaat
    for (int x = 0; x < 8; ++x) {
        piecePositions_[1][x] = {"pawn", "white"};
    }

    // Valkoiset sotilaat
    for (int x = 0; x < 8; ++x) {
        piecePositions_[6][x] = {"pawn", "black"};
    }

    // Alin rivi
    piecePositions_[7] = {
        {0, {"rook", "black"}},
        {1, {"knight", "black"}},
        {2, {"bishop", "black"}},
        {3, {"queen", "black"}},
        {4, {"king", "black"}},
        {5, {"bishop", "black"}},
        {6, {"knight", "black"}},
        {7, {"rook", "black"}}
    };
}


void MainWindow::drawPieces() {
    for (auto it = piecePositions_.begin(); it != piecePositions_.end(); ++it) {
        int y = it->first;
        for (auto jt = it->second.begin(); jt != it->second.end(); ++jt) {
            int x = jt->first;
            QString pieceType = jt->second.first;
            QString pieceColor = jt->second.second;

            QString squareColor = ((x + y) % 2) == 0 ? "bl" : "wt";

            QString colorCode = (pieceColor == "white") ? "wt" : "bl";
            QString imagePath = QString(":pieces/%1-%2-on-%3.png")
                                .arg(colorCode)
                                .arg(pieceType)
                                .arg(squareColor);

            QLabel* square = boardSquares_.at(y * 8 + x);
            QPixmap pixmap;
            if (!pixmap.load(imagePath)) {
                // Jos ei löydy, käytetään tyhjää ruutukuvaa
                pixmap.load(QString(":pieces/empty-%1.png").arg(squareColor));
            }
            square->setPixmap(pixmap);
            square->setScaledContents(true);
        }
    }
}


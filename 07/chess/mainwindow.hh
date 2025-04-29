#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
#include <QLabel>

using namespace std;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void ChessBoard();
    void initializePieces();
    void drawPieces();

    QWidget* centralWidget_;
    QGridLayout* layout_;
    vector<QLabel*> boardSquares_;
    map<int, map<int, pair<QString, QString>>> piecePositions_;
};

#endif

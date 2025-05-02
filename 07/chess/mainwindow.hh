#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QSignalMapper>
#include <QVector>
#include <QApplication>

#include <chess.hh>

using namespace std;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void square_click(int x);

    void restart_game_button();

    void quit_game_button();

private:
    QWidget* centralWidget_;
    QGridLayout* layout_;
    QLabel* info_label_;
    QPushButton* restart_button_;
    QPushButton* quit_button_;
    vector<QPushButton*> boardSquares_;
    set<Coord> available_move_;
    Coord coordinates_;
    Chess game_;

    void ChessBoard();

    bool is_marked();

    void update_board();

    QString get_piece_icon(Coord coord);
};

#endif


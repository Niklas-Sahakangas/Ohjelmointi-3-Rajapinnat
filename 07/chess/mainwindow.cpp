#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    ChessBoard();
    game_.start_game();
    update_board();
}

MainWindow::~MainWindow()
{

}

void MainWindow::square_click(int x)
{
    // Tarkastetaan onko peli käynnissä
    if(game_.get_game_state() != IN_PROGRESS){
        return;
    }

    // Lasketaan ruudulle koordinaatit ja tallennetaan tieto
    int row = x / BOARD_SIZE;
    int col = x % BOARD_SIZE;

    Coord click = {row, col};

    // Tarkastetaan onko ruudussa nappulaa
    shared_ptr<ChessPiece> piece = game_.get_board().get_piece_at(click);

    // Tarkastetaan kuuluko pelaajalle tietty nappula
    if (piece and piece->get_color() == game_.get_current_turn()){

        coordinates_ = click;

        available_move_ = piece->get_allowed_moves(game_.get_board());
    }
    else if (coordinates_ != NULL_COORD and is_marked()){

        shared_ptr <ChessPiece> selectedPiece = game_.get_board().get_piece_at(coordinates_);

        game_.make_move(selectedPiece, click);

        coordinates_ = NULL_COORD;

        available_move_.clear();
    }
    else{
        coordinates_ = NULL_COORD;

        available_move_.clear();
    }

    update_board();
}

void MainWindow::restart_game_button()
{
    game_.start_game(); // Aloitetaan uusi peli
    coordinates_ = NULL_COORD;
    available_move_.clear(); // Tyhjennetään aikaisempi data
    update_board();
}

void MainWindow::quit_game_button()
{
    QApplication::quit();
}

void MainWindow::ChessBoard()
{
    centralWidget_ = new QWidget(this);
    layout_ = new QGridLayout(centralWidget_);
    layout_->setSpacing(0);

    // Luodaan for silmukalla shakkilaudan pohja (8x).
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            QPushButton* square = new QPushButton(this);
            square->setFixedSize(60, 60);

            int index = row * BOARD_SIZE + col;
            boardSquares_.push_back(square);

            layout_->addWidget(square, row, col);

            // Yhdistetään klikkaus shakkilaudan jokaiseen ruutuun
            connect(square, &QPushButton::clicked, [this, index]() {
                square_click(index);
            });
        }
    }

    // Info-teksti ja painikkeet
    info_label_ = new QLabel("Vuorossa: Valkoinen", this);
    restart_button_ = new QPushButton("Aloita alusta", this);
    quit_button_ = new QPushButton("Lopeta", this);

    // Toimintojen yhdistäminen
    connect(restart_button_, &QPushButton::clicked, this, &MainWindow::restart_game_button);
    connect(quit_button_, &QPushButton::clicked, this, &MainWindow::quit_game_button);

    // Lisätään napit
    layout_->addWidget(info_label_, BOARD_SIZE, 0, 1, 4);
    layout_->addWidget(restart_button_, BOARD_SIZE, 4, 1, 2);
    layout_->addWidget(quit_button_, BOARD_SIZE, 6, 1, 2);

    setCentralWidget(centralWidget_);
}


bool MainWindow::is_marked()
{
    return available_move_.size() > 0;
}

void MainWindow::update_board()
{
    // Käydään läpi jokainen shakkilaudan ruutu ja asetetaan sopiva kuva
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            Coord coord = {row, col};
            QPushButton* square = boardSquares_.at(row * BOARD_SIZE + col);

            QString iconPath = get_piece_icon(coord);
            QIcon icon(iconPath);
            square->setIcon(icon);
            square->setIconSize(QSize(60, 60)); // tehdään nappulasta 60x60

            // Asetetaan ruudun väri
            if ((row + col) % 2 == 0) {
                square->setStyleSheet("background-color: white;");
            } else {
                square->setStyleSheet("background-color: black;");
            }
        }
    }

    // Päivitetään infotekstiä pelin tilanteen mukaan
    if (game_.get_game_state() != IN_PROGRESS) {
        if (game_.get_game_state() == WHITE_WIN) {
            info_label_->setText("Valkoinen voitti!");
        } else if (game_.get_game_state() == BLACK_WIN) {
            info_label_->setText("Musta voitti!");
        } else {
            info_label_->setText("Tasapeli!");
        }
    } else {
        QString turn = (game_.get_current_turn() == WHITE) ? "Valkoinen" : "Musta";
        info_label_->setText("Vuorossa: " + turn);
    }
}

QString MainWindow::get_piece_icon(Coord coord)
{
    auto piece = game_.get_board().get_piece_at(coord);

    // jos ei nappulaa ruudussa, palautetaan tyhjä.
    if (!piece) {
        return ":/pieces/empty.png";
    }

    // Etsitään nappulan tyyppi
    static const QStringList pieceNames = {
        "pawn", "rook", "king", "bishop", "queen", "knight"
    };
    int typeIndex = piece->get_type();

    // Määritetään ruudun ja nappulan väri
    QString pieceType = pieceNames[typeIndex];
    QString color = (piece->get_color() == WHITE) ? "wt" : "bl";

    QString squareColor = ((coord.row + coord.col) % 2 == 0) ? "wt" : "bl";

    // Palautetaan polusta haluttu kuva
    return QString(":/pieces/%1-%2-on-%3.png").arg(color, pieceType, squareColor);
}

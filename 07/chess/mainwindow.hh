/* Mainwindow.hh
 *
 * Luokka Mainwindow toteuttaa ohjelmaan graafisen käyttöliittymän, jossa
 * on 8x8 peliruudukko (musta/valkoinen) ja nappulat funktion resetoimiseen
 * ja lopettamiseen. Käyttöliittymässä on myös tekstitiedosto, joka päivittää
 * ohjelman tilannetta.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 * Palautteen kieli (fi/en): fi
 */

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

    /*
     * Funktiossa tarkastetaan klikkaukset
     * ja päivittää pelitilanne sen perusteella.
     * Param: int x
     */
    void square_click(int x);

    /*
     * Funktio asettaa pelinappulat takaisin alkuperäiseen
     * järjestykseen ja resetoi pelin. Nollataan aikaisemman
     * pelin tiedot.
     */
    void restart_game_button();

    /*
     * Pelin lopetusfunktio, joka hoitaa graafiseen
     * käyttöliittymään sulkemisen.
     */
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

    /*
     * Funktiossa asetetaan graafisen käyttöliittymän pohja, pelinapit,
     * sekä tekstikenttä ja painikkeet. Funktiossa myös yhdisetään
     * ohjelman toiminnot graafiseen käyttöliittymään.
     */
    void ChessBoard();

    /*
     * Funktiossa tarkastetaan tietyn nappulan tila, että
     * onko nappula painettuna.
     * return: true (jos mahdollisia siirtoja)
     */
    bool is_marked();

    /*
     * Funktiossa päivitetään alustetulle shakkilaudalle värit ja
     * jokaiselle kohdalle myös sopiva kuva. Funktio myös päivittää
     * info-tekstin tilaa.
     */
    void update_board();

    /*
     * Funktiossa tarkastetaan onko ruudussa mitään ja, jos ruudussa
     * on nappula niin palautetaan polusta haluttu kuva värin ja tyypin
     * mukaan.
     * param: Coord coord
     * return QString("")
     */
    QString get_piece_icon(Coord coord);
};

#endif


#include <QtTest>
#include "iostream"

// add necessary includes here
#include "../gameboard.hh"

class PathTest : public QObject
{
    Q_OBJECT

public:
    PathTest();
    ~PathTest();

private slots:
    void initTestCase();
    void cleanupTestCase();
    void test_successful_move();
    void test_fail_move();
    void test_valid_moves();
    void test_valid_moves_data();

};

PathTest::PathTest()
{

}

PathTest::~PathTest()
{

}

void PathTest::initTestCase()
{

}

void PathTest::cleanupTestCase()
{

}

void PathTest::test_successful_move() {
    GameBoard board;
    board.initialFill();  // Alustetaan pelilauta

    Location start = {1, 0};  // Paikassa (0,0) on 'G'
    Location destination = {2, 2};  // Tyhjä paikka

    bool result = board.move(start, destination);

    QVERIFY(result);

}

void PathTest::test_fail_move() {
    GameBoard board;
    board.initialFill();  // Alustetaan pelilauta

    Location start = {0, 0};  // Paikassa (0,0) on 'G'
    Location destination = {0, 1};  // Tyhjä paikka

    bool result = board.move(start, destination);

    QVERIFY(!result);
}


void PathTest::test_valid_moves()
{
    QFETCH(Location, start);
    QFETCH(Location, dest);
    QFETCH(bool, expected);

    GameBoard board;
    board.initialFill(); // Alustetaan pelilauta

    QCOMPARE(board.isValidLocations(start, dest), expected);
}

void PathTest::test_valid_moves_data()
{
    QTest::addColumn<Location>("start");
    QTest::addColumn<Location>("dest");
    QTest::addColumn<bool>("expected");

    QTest::newRow("first_valid_move") << Location{1, 0}<< Location{1, 3}<< true; // Siirretään (2,1) -> (2,4)
    QTest::newRow("second_valid_move") << Location{1, 4}<< Location{1, 1}<< true; // Siirretään (2,5) -> (2,2)

    QTest::newRow("first_invalid_move") << Location{3, 1}<< Location{2, 2}<< false; // Siirretään toisen napin yli
    QTest::newRow("second_invalid_move") << Location{1, 4}<< Location{2, 4}<< false; // Siirretään ulos laudalta
}
QTEST_APPLESS_MAIN(PathTest)

#include "tst_pathtest.moc"

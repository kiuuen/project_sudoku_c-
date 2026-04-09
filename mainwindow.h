#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QButtongroup>
#include <QMainWindow>
#include "sudokumotor.h"
#include <QThread>
#include <QStyledItemDelegate>
#include <QPainter>
#include <QPen>
#include <QPushButton>
#include <QScreen>
#include <QRect>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void button_pressed(int id);
    void square_pressed(int row, int col);

private:
    int heightReference = 800;
    int widthReference = 450;
    Ui::MainWindow *ui;
    sudoku *sudokuGame; // creates a pointer to the object sudokuGame
    QButtonGroup *buttons_group;
    QButtonGroup *squares_group;
    int rowSelected = -1;
    int colSelected = -1;
    int tries = 0;
    float refactor;
    QString difficulty = "No difficulty";
    int time = 0;
};

#endif // MAINWINDOW_H

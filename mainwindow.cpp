#include "mainwindow.h"
#include "./ui_mainwindow.h"
class SudokuDelegate : public QStyledItemDelegate {
private:
    int subGrid;
    int selRow;
    int selCol;

public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const {
        QStyledItemDelegate::paint(painter, option, index);
        painter->save();
        bool sameRow = false;
        bool sameCol = false;
        bool sameSubGrid = false;
        // public cause dont wanna waste more time
        if (selRow != -1) {
            sameRow = (index.row() == selRow); // if the row matches, then its true (only paints true squares)
            sameCol = (index.column() == selCol);
            sameSubGrid = (index.row() / subGrid == selRow / subGrid &&
                                index.column() / subGrid == selCol / subGrid);
        }
        if (sameRow || sameCol || sameSubGrid) {
            painter->save();
            painter->fillRect(option.rect, QColor(0, 0, 255, 50)); // rgb, 255 its blue
            painter->restore();
        }
        QPen pen(Qt::black, 1);
        painter->setPen(pen);
        if (index.column() % this->subGrid  == 0 && index.column() > 0) {
            painter->drawLine(option.rect.topLeft(), option.rect.bottomLeft());
        }

        if (index.row() % this->subGrid == 0 && index.row() > 0) {
            painter->drawLine(option.rect.topLeft(), option.rect.topRight());
        }
        painter->restore();
    }
    void setSeletion(int row, int col) {
        this->selRow = row;
        this->selCol = col;
    }
    explicit SudokuDelegate(int subGridW = 3, bool selRowW = -1, bool selColW = -1, QObject *parent = nullptr) : subGrid(subGridW), selCol(selColW), selRow(selRowW), QStyledItemDelegate(parent){};
};
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->showMaximized();
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, [=]() {
        this->time++;
        ui->timeText->setText("Time: " + QString::number(time));
    });
    timer->start(1000);
    QRect screen = QGuiApplication::primaryScreen()->geometry();
    this->refactor =(float)screen.width() / 800.0f;
    // not use divisition between ints (=0)
    // cause i use 800x450 has my default, the refactor is the user screen height/800
    const auto widgets = ui->centralwidget->findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly);
    for (QWidget* w : std::as_const(widgets)) {
        w->setGeometry(w->x() * refactor, w->y() * refactor, w->width() * refactor, w->height() * refactor);
        // x, y, width, height
        QFont f = ui->sudokuTable->font();
        int currentPixelSize = f.pixelSize();
        if (currentPixelSize <= 0) {
            currentPixelSize = QFontInfo(f).pixelSize();
        }
        f.setPixelSize(qMax(1, (int)(currentPixelSize * refactor)));
        w->setFont(f);
    }
    // now al widget get refactorized, with his font, only for comodity in the design and auto adjust
    // for differents resolutons; also dont use a resize cause is a waste of time and only stress me...
    sudokuGame = new sudoku(35, {}, 25); // creates the object in the previous declared pointer
    // DONT forget to destroy this, cause is a object in header...
    SudokuDelegate *m_delegate = new SudokuDelegate(sudokuGame->getSubGridSize(), ui->sudokuTable);
    ui->sudokuTable->setItemDelegate(m_delegate);
    // Ok, so now the parent is te table, so the order or destroy ui -> table, destroys the object
    // other option is the window to be the parent, its the same
    ui->sudokuTable->setRowCount(sudokuGame->getN());
    ui->sudokuTable->setColumnCount(sudokuGame->getN());
    ui->sudokuTable->horizontalHeader()->hide();
    ui->sudokuTable->verticalHeader()->hide();
    ui->sudokuTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->sudokuTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->sudokuTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->sudokuTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->notSelectedAlert->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->notSelectedAlert->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->triesText->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->triesText->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    for (int row = 0; row < sudokuGame->getN(); row++) {
        for (int col = 0; col < sudokuGame->getN(); col++) {
            int num = sudokuGame->getNumUserBoard(row, col);
            QString numToText = (num == 0) ? "" : QString::number(num); // if is empty -> gonna be "", else -> the number to string
            QTableWidgetItem *item = new QTableWidgetItem(numToText); // put the text into the table (new object, DESTROY AFTER)
            // cause is in a table, destroys with his table; (destroy ui -> table -> items)
           item->setTextAlignment(Qt::AlignCenter); // center the text
            ui->sudokuTable->setItem(row, col, item);
        }
    }
    QButtonGroup *buttons_group = new QButtonGroup(this);
    for (int n = 1; n <= sudokuGame->getN(); n++) {     // id 1 - N
        QString buttonName = QString("%1").arg(n);
        QPushButton *newButton = new QPushButton(buttonName, this);
        buttons_group->addButton(newButton);
        buttons_group->setId(newButton, n);
        newButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        ui->buttonsLayout->addWidget(newButton);
    }
    connect(buttons_group, &QButtonGroup::idClicked, this, [=](int id) {
        this->button_pressed(id);
    });
    connect(ui->sudokuTable, &QTableWidget::cellClicked,this, [=](int row, int col) {
        this->square_pressed(row, col);
        m_delegate->setSeletion(row, col);
        ui->sudokuTable->viewport()->update();
    });
    QPixmap sausagePhoto(":/new/prefix1/sausage.png");
    ui->sausageLabel->setPixmap(sausagePhoto);
    QPixmap burbleThink(":/new/prefix1/images/pensando2.png");
    ui->thinkingLabel->setPixmap(burbleThink);
    ui->timeText->setText("Time: 0");
    ui->difficultyText->setText("Difficulty: " + sudokuGame->getDifficultyString());
    ui->triesText->setText("Tries: 0");
}

MainWindow::~MainWindow()
{
    delete ui;
    delete sudokuGame;
}
void MainWindow::square_pressed(int row, int col) {
    this->rowSelected = row;
    this->colSelected = col;
    QTableWidgetItem *item = ui->sudokuTable->item(row, col);
    if (!item) {
        item = new QTableWidgetItem("");
        ui->sudokuTable->setItem(row, col, item);
    }
    if (item) {
        ui->sudokuTable->setCurrentItem(item);
    }
    ui->notSelectedAlert->setText("Square [" + QString::number(row+1) + "," + QString::number(col+1) + "] selected");
    item->setSelected(true);
}
void MainWindow::button_pressed(int id) {
    if (rowSelected == -1 || colSelected == -1) {
        ui->notSelectedAlert->setTextColor(Qt::yellow);
        ui->notSelectedAlert->setText("Select the square first");
        QTimer::singleShot(3000, [=]() {
            ui->notSelectedAlert->setText("");
        });
    } else {
        if (sudokuGame->getNumUserBoard(rowSelected, colSelected) != 0) {
            ui->notSelectedAlert->setTextColor(Qt::yellow);
            ui->notSelectedAlert->setText("This square has already a number on it...");
            QTimer::singleShot(3000, [=]() {
                ui->notSelectedAlert->setText("");
            });
        } else {
            if (id != sudokuGame->getNum(rowSelected, colSelected)) {
                ui->notSelectedAlert->setTextColor(Qt::red);
                ui->notSelectedAlert->setText("Error!! you have: " + QString::number(3 - this->tries) + " left");
                this->tries++;
                ui->triesText->setText("Tries: " + QString::number(this->tries));
                QTimer::singleShot(3000, [=]() {
                    ui->notSelectedAlert->setText("");
                });
            } else {
                ui->notSelectedAlert->setTextColor(Qt::green);
                ui->notSelectedAlert->setText("Correct!!! u are a genius");
                QTimer::singleShot(3000, [=]() {
                    ui->notSelectedAlert->setText("");
                });
                QTableWidgetItem *item = new QTableWidgetItem(QString::number(id));
                item->setTextAlignment(Qt::AlignCenter);
                ui->sudokuTable->setItem(rowSelected, colSelected, item);
                sudokuGame->setNumUserBoard(rowSelected, colSelected);
                // the setNumUserBoard is cause a bug when u click on a != 0 square, but when is correct is only in the
                // front, so set in the back the number also now
            }
        }
    }
    if (this->tries == 3) {
        ui->notSelectedAlert->setTextColor(Qt::red);
        ui->notSelectedAlert->setText("You lose!!!! try again");
        QTimer::singleShot(3000, [=]() {
            ui->notSelectedAlert->setText("");
        });
        ui->notSelectedAlert->setTextColor(Qt::red);
        ui->winLabel->setText("YOU LOSE!!! NOT WORRY, YOU CAN TRY AGAIN ANOTHER SUDOKU\nTHE LOSS IS A LEARNING REQUIRED TO THE VICTORY");
        ui->winLabel->setAlignment(Qt::AlignCenter);

    }
    if (sudokuGame->getUserBoard() == sudokuGame->getBoard()) {
        ui->notSelectedAlert->setTextColor(Qt::green);
        ui->winLabel->setText("YOU WIN!!! CONGRATULATIONS!! IM SO PROUD OF U");
        ui->winLabel->setAlignment(Qt::AlignCenter);
    }
}
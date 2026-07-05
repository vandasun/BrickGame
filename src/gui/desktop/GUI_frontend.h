#ifndef GUI_FRONTEND_H
#define GUI_FRONTEND_H

#include <QApplication>
#include <QDebug>
#include <QElapsedTimer>
#include <QGridLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMainWindow>
#include <QPainter>
#include <QPixmap>
#include <QTimer>
#include <QWidget>

#include "../../brick_game/common.h"

namespace my {

#define SEGMENT_SIZE 30

class MainWindow : public QMainWindow {
 public:
  MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
    resize(400, 300);

    QWidget *centralWidget = new QWidget(this);
    QGridLayout *layout = new QGridLayout(centralWidget);

    matrix_label = new QLabel(this);
    layout->addWidget(matrix_label, 0, 0, 10, 1, Qt::AlignTop);
    matrix_next_label = new QLabel(this);
    layout->addWidget(matrix_next_label, 4, 1, Qt::AlignTop);

    record_label = new QLabel(this);
    layout->addWidget(record_label, 0, 1, Qt::AlignTop);
    score_label = new QLabel(this);
    layout->addWidget(score_label, 1, 1, Qt::AlignTop);
    level_label = new QLabel(this);
    layout->addWidget(level_label, 2, 1, Qt::AlignTop);
    next_label = new QLabel(this);
    layout->addWidget(next_label, 3, 1, Qt::AlignTop);

    centralWidget->setLayout(layout);

    setCentralWidget(centralWidget);

    autoUpdateTimer = new QTimer(this);
    connect(autoUpdateTimer, &QTimer::timeout, this,
            &MainWindow::processing_state);
    autoUpdateTimer->start(START_SPEAD_SNAKE);

    last_user_action = Nosig;
    init_game_state();
  }

 protected:
  void keyPressEvent(QKeyEvent *event) override;

 private:
  QLabel *matrix_label;
  QLabel *matrix_next_label;
  QTimer *autoUpdateTimer;

  QLabel *record_label;
  QLabel *score_label;
  QLabel *level_label;
  QLabel *next_label;

  UserAction_t last_user_action;

  QPixmap print_matrix(int ROWS, int COLS, int **matrix);
  void print_frame(GameInfo_t status);
  void print_end_frame();
  void processing_state();
  UserAction_t get_signal(QKeyEvent *event);
};
}  // namespace my
#endif
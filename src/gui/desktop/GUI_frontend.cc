#include "GUI_frontend.h"

namespace my {

QPixmap MainWindow::print_matrix(int ROWS, int COLS, int **matrix) {
  QPixmap pixmap(COLS * SEGMENT_SIZE, ROWS * SEGMENT_SIZE);
  QPainter painter(&pixmap);

  for (int row = 0; row < ROWS; ++row)
    for (int col = 0; col < COLS; ++col) {
      QColor color = matrix[row][col] == 0 ? Qt::white : Qt::black;
      painter.fillRect(col * SEGMENT_SIZE, row * SEGMENT_SIZE, SEGMENT_SIZE,
                       SEGMENT_SIZE, color);
    }

  return pixmap;
}

void MainWindow::print_frame(GameInfo_t status) {
  QPixmap pixmap = print_matrix(ROWS_MAP, COLS_MAP, status.field);
  QPixmap pixmap_next = print_matrix(2, 4, status.next);

  matrix_label->setPixmap(pixmap);
  matrix_next_label->setPixmap(pixmap_next);

  record_label->setText(QString("RECORD: \n%1").arg(status.high_score));
  score_label->setText(QString("SCORE: \n%1").arg(status.score));
  level_label->setText(QString("LEVEL: \n%1").arg(status.level));
  next_label->setText(QString("NEXT: \n"));
}

void MainWindow::print_end_frame() {
  GameInfo_t status = updateCurrentState();

  if (status.score == 200 && status.level == 10)
    matrix_label->setText(
        QString("YORE SCORE: %1! YOU WON!!!").arg(status.score));
  else
    matrix_label->setText(QString("YORE SCORE: %1!").arg(status.score));

  matrix_next_label->setText(QString(" "));
  record_label->setText(QString(""));
  score_label->setText(QString(""));
  level_label->setText(QString(""));
  next_label->setText(QString(""));
}

void MainWindow::processing_state() {
  userInput(last_user_action, 0);

  switch (*get_game_state()) {
    case START:
      matrix_label->setText(QString("PRESS ENTER TO START"));
      break;
    case GAMEOVER:
      print_end_frame();
      break;
    case EXIT_STATE:
      if (last_user_action != Nosig) QCoreApplication::quit();
      break;
    default:
      GameInfo_t status = updateCurrentState();
      print_frame(status);
      autoUpdateTimer->start(status.speed);
      break;
  }

  last_user_action = Nosig;
}

UserAction_t MainWindow::get_signal(QKeyEvent *event) {
  UserAction_t rc;

  if (event->key() == Qt::Key_Up)
    rc = Up;
  else if (event->key() == Qt::Key_Down)
    rc = Down;
  else if (event->key() == Qt::Key_Left)
    rc = Left;
  else if (event->key() == Qt::Key_Right)
    rc = Right;
  else if (event->key() == Qt::Key_Escape)
    rc = Terminate;
  else if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
    rc = Start;
  else if (event->text() == ' ')
    rc = Pause;
  else if (event->text() == 'a' || event->text() == 'A')
    rc = Action;

  return rc;
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
  last_user_action = get_signal(event);
  QMainWindow::keyPressEvent(event);
}

}  // namespace my
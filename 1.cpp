#include <iostream>
#include <conio.h>
#include <chrono>
#include <windows.h>
using namespace std;
#define X 10
#define Y 10
#define MIN_STEP_TIME 100
#define MAX_STEP_TIME 300
#define FRAME_TIME 10
void setCursorPosition(short x, short y) {
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Получаем дескриптор консоли
  COORD position = { x, y }; // Устанавливаем координаты
  SetConsoleCursorPosition(hConsole, position); // Перемещаем курсор
}
struct Block {
  Block* prev;
  uint16_t x;
  uint16_t y;
};
void ris(Block* b, int16_t x_d, int16_t y_d, int16_t x_f, int16_t y_f, uint32_t score) {
  for (int y = 0; y < Y; y++) {
    setCursorPosition(X, y);
    cout << "?";
  }
  for (int x = 0; x < X; x++) {
    setCursorPosition(x, Y);
    cout << "?";
  }
  setCursorPosition(X, Y);
  cout << "?";
  Block* iter = b;
  setCursorPosition(iter->x, iter->y);
  cout << "@";
  while (iter->prev != nullptr) {
    iter = iter->prev;
    setCursorPosition(iter->x, iter->y);
    cout << "0";
  }
  if (x_d != -1 && y_d != -1) {
    setCursorPosition(x_d, y_d);
    cout << " ";
  }
  if (x_f != -1 && y_f != -1) {
    setCursorPosition(x_f, y_f);
    cout << "X";
  }
  setCursorPosition(1, Y+1);
  cout << score;
}
uint8_t move(Block* b, int8_t x, int8_t y, int16_t* x_d, int16_t* y_d, int16_t* x_f, int16_t* y_f, uint32_t* score) {
  static bool gen_f = true;
  if (b->x + x >= 0 && b->x + x < X && b->y + y >= 0 && b->y + y < Y) {
    if (gen_f) {
      *x_f = rand() % X;
      *y_f = rand() % Y;
      gen_f = false;
    }
    Block* iter = b;
    uint16_t prevx, prev2x;
    uint16_t prevy, prev2y;
    prevx = iter->x;
    prevy = iter->y;
    iter->x = iter->x + x;
    iter->y = iter->y + y;
    while (iter->prev != nullptr) {
      iter = iter->prev;
      if (iter->x == b->x && iter->y == b->y) {
        return 0;
      }
      while (iter->x == *x_f && iter->y == *y_f) {
        *x_f = rand() % X;
        *y_f = rand() % Y;
      }
      prev2x = iter->x;
      prev2y = iter->y;
      iter->x = prevx;
      iter->y = prevy;
      prevx = prev2x;
      prevy = prev2y;
    }
    if (b->x == *x_f && b->y == *y_f) {
      gen_f = true;
      *x_f = -1;
      *y_f = -1;
      iter->prev = new Block{ nullptr, prevx, prevy };
      *score += 1;
    }
    else {
      *x_d = prevx;
      *y_d = prevy;
    }
    return 1;
  }
  return 0;
}
int main() {
  std::chrono::steady_clock::time_point t_f = std::chrono::steady_clock::now();
  std::chrono::steady_clock::time_point t_s = std::chrono::steady_clock::now();
  uint16_t STEP_TIME = MAX_STEP_TIME;
  uint32_t score = 1;
  int16_t x_d = -1;
  int16_t y_d = -1;
  int16_t x_f = -1;
  int16_t y_f = -1;
  Block golova = { nullptr, 5, 5};
  golova.prev = new Block{ nullptr, 6, 5};
  int8_t dx = 0;
  int8_t dy = -1;
  ris(&golova, x_d, y_d, x_f, y_f, score);
  while (1) {
    if (_kbhit()) {
      char c = _getch();
      switch (c) {
      case 'w':
        if (golova.y - golova.prev->y != 1)  {
          dx = 0;
          dy = -1;
        }
        break;
      case 's':
        if (golova.y - golova.prev->y != -1) {
          dx = 0;
          dy = 1;
        }
        break;
      case 'a':
        if (golova.x - golova.prev->x != 1) {
          dx = -1;
          dy = 0;
        }
        break;
      case 'd':
        if (golova.x - golova.prev->x != -1) {
          dx = 1;
          dy = 0;
        }
        break;
      }
    }
    
    STEP_TIME = (MAX_STEP_TIME - MIN_STEP_TIME) * (X * Y - score) / (X * Y) + MIN_STEP_TIME;

    if (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t_s).count() > STEP_TIME) {
      if (!move(&golova, dx, dy, &x_d, &y_d, &x_f, &y_f,&score)) {
        ris(&golova, x_d, y_d, x_f, y_f,score);
        break;
      }
      t_s = std::chrono::steady_clock::now();
    }

    if (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t_f).count() > FRAME_TIME) {
      ris(&golova, x_d, y_d, x_f, y_f,score);
      t_f = std::chrono::steady_clock::now();
    }
  };
}

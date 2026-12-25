// Checked VM only. Both threads start a lifetime in the same storage.
#include <new>
#include <thread>

struct Cell {
  int value;
};
Cell cell;
void replace_cell() { ::new (&cell) Cell; }

int main() {
  std::thread worker(replace_cell);
  replace_cell();
  worker.join();
  return 42;
}

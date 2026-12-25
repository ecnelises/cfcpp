struct Cell {
  int value = 0;
  Cell() = default;
  Cell(const Cell&) : value(21) {}
  Cell(Cell&&) : value(42) {}
};
struct Box { Cell data; };
int peer() {
  Box arg;
  Box dest = static_cast<Box&&>(arg);
  return dest.data.value / 2;
}

/* cf-test
purpose = "A discarded branch keeps its initialization out of the comparison of copy definitions."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/odr-copy-discarded.cc"]
*/
struct Cell {
  int value = 0;
  Cell() = default;
  Cell(const Cell&) : value(21) {}
  Cell(Cell&&) : value(42) {}
};
struct Box { Cell data; };
int peer();
int main() {
  Box a;
  if constexpr (false) { Box b = a; }
  return peer() * 2;
}

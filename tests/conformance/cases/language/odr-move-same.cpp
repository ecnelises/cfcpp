/* cf-test
purpose = "Accept matching implicit move operations in separate translation units."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/odr-move-same.cc"]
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
  Box arg;
  Box dest = static_cast<Box&&>(arg);
  return peer() + dest.data.value / 2;
}

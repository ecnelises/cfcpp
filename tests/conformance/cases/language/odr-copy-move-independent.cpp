/* cf-test
purpose = "Compare copy and move selections independently even when they construct the same subobject."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/odr-copy-move-independent.cc"]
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

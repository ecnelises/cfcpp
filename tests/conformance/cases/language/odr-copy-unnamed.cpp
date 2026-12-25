/* cf-test
purpose = "Classes with internal linkage can select unrelated subobject constructors."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/odr-copy-unnamed.cc"]
*/
namespace {
struct Cell {
  int value = 0;
  Cell() = default;
  Cell(Cell&) : value(21) {}
  Cell(Cell&&) : value(42) {}
};
struct Box { Cell data; };
}
int peer();
int main() {
  Box arg;
  Box dest = arg;
  return peer() + dest.data.value;
}

/* cf-test
purpose = "Several uses in one translation unit correspond to a single implicit copy definition."
clauses = ["basic.def.odr", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/odr-copy-repeat.cc"]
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
  Box b = a;
  Box c = b;
  return peer() + c.data.value;
}

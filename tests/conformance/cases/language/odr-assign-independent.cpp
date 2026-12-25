/* cf-test
purpose = "Copy and move assignment of the same type can legitimately select different functions."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/odr-assign-independent.cc"]
*/
struct Cell {
  int n = 0;
  void operator=(const Cell&) { n = 21; }
  void operator=(Cell&&) { n = 41; }
};
struct Box { Cell c; };
int peer();
int main() { Box a{}, b{}; a = static_cast<Box&&>(b); return peer() + a.c.n - 20; }

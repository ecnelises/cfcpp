/* cf-test
purpose = "Identical assignments to class members in two translation units agree."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/odr-assign-same.cc"]
*/
struct Cell {
  int n = 0;
  void operator=(const Cell&) { n = 21; }
  void operator=(Cell&&) { n = 41; }
};
struct Box { Cell c; };
int peer();
int main() { Box a{}, b{}; a = b; return peer() + a.c.n; }

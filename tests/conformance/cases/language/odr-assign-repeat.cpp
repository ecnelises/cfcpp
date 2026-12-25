/* cf-test
purpose = "Per-unit deduplication allows repeated uses of the same memberwise assignment."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/odr-assign-repeat.cc"]
*/
struct Cell {
  int n = 0;
  void operator=(const Cell&) { n = 21; }
  void operator=(Cell&&) { n = 41; }
};
struct Box { Cell c; };
int peer();
int main() { Box a{}, b{}; a = b; b = a; return peer() + a.c.n; }

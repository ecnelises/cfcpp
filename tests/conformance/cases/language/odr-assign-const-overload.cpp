/* cf-test
purpose = "Keep assignment overloads with const and mutable source parameters separate."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/odr-assign-const-overload.cc"]
*/
struct Cell {
  int n = 0;
  void operator=(Cell&) { n = 17; }
  void operator=(const Cell&) { n = 25; }
};
struct Box {
  Cell c;
  Box& operator=(Box&) = default;
  Box& operator=(const Box&) = default;
};
int peer();
int main() { Box a{}, b{}; a = static_cast<const Box&>(b); return peer() + a.c.n; }

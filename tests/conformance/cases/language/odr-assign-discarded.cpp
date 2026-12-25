/* cf-test
purpose = "Exclude assignments in discarded branches from the set of required definitions."
clauses = ["basic.def.odr", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/odr-assign-discarded.cc"]
*/
struct Tag {};
constexpr int tag(...) { return 2; }
template<class T> struct Cell {
  int n = 0;
  void operator=(const Cell&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const volatile Cell&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box { Cell<Tag> c; };
int peer();
int main() { Box a{}, b{}; a = b; return peer() + a.c.n; }

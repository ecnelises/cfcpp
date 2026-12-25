/* cf-test
purpose = "A move assignment supplies an xvalue source and an lvalue destination to each member."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(Cell&&) && { n = 1; }
  void operator=(const Cell&) & { n = 42; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = static_cast<Row&&>(b);
  return a.c.n;
}

/* cf-test
purpose = "Discard candidates with an incompatible receiver before comparing value and reference parameters."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(Cell) & { n = 42; }
  void operator=(const Cell&) && { n = 1; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

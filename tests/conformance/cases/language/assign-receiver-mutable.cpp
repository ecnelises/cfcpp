/* cf-test
purpose = "A non-const destination selects the less cv-qualified implicit object binding."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(const Cell&) { n = 42; }
  void operator=(const Cell&) const { n = 1; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

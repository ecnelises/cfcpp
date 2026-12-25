/* cf-test
purpose = "A const class member can call a const assignment operator even though a const scalar member prevents assignment."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(const Cell&) const { n = 42; }
  void operator=(const Cell&) { n = 1; }
};
struct Row { const Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

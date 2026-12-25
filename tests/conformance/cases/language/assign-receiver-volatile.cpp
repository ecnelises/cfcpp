/* cf-test
purpose = "A volatile class member requires a volatile-qualified object and source binding."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(const volatile Cell&) volatile { n = 42; }
  void operator=(const Cell&) { n = 1; }
};
struct Row { volatile Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

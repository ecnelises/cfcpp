/* cf-test
purpose = "An lvalue-qualified defaulted assignment remains callable beside a user-provided rvalue-qualified overload."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  Cell& operator=(const Cell&) & = default;
  void operator=(const Cell&) && { n = 1; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{{42}};
  a = b;
  return a.c.n;
}

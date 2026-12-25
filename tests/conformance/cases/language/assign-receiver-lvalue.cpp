/* cf-test
purpose = "Memberwise assignment uses the lvalue-qualified overload for the destination."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "run"
result = 42
*/
struct Cell {
  mutable int n;
  void operator=(const Cell&) & { n = 42; }
  void operator=(const Cell&) && { n = 1; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

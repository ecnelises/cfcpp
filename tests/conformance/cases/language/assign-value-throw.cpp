/* cf-test
purpose = "An exception during parameter construction leaves previously assigned elements intact and skips later operators."
clauses = ["class.copy.assign", "except.spec"]
mode = "run"
result = 42
*/
int made;
int called;
struct Cell {
  int n;
  Cell() : n(0) {}
  Cell(const Cell&) : n(41) { if (++made == 2) throw 1; }
  Cell& operator=(Cell x) { ++called; n = x.n; return *this; }
};
struct Row { Cell c[3]; };
int main() {
  Row a{}, b{};
  try { a = b; }
  catch (int) { return a.c[0].n + called; }
  return 2;
}

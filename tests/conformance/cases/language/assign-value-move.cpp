/* cf-test
purpose = "An implicit move assignment constructs a member assignment parameter from an xvalue."
clauses = ["class.copy.assign", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Cell {
  int n;
  Cell() : n(1) {}
  Cell(const Cell&, int i = 21) : n(i) {}
  Cell(Cell&&, int i = 42) : n(i) {}
  Cell& operator=(Cell other) { n = other.n; return *this; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = static_cast<Row&&>(b);
  return a.c.n;
}

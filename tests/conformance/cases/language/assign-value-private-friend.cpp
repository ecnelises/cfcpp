/* cf-test
purpose = "Use the access of the enclosing class when initializing a member assignment's value parameter."
clauses = ["class.copy.assign", "class.access"]
mode = "run"
result = 42
*/
struct Row;
struct Cell {
  int n;
  Cell() : n(21) {}
  Cell& operator=(Cell x) { n = x.n; return *this; }
private:
  friend struct Row;
  Cell(const Cell& x) : n(2 * x.n) {}
};
struct Row { Cell c; };
int main() {
  Row a{}, b{};
  a = b;
  return a.c.n;
}

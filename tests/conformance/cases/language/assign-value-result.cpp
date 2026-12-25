/* cf-test
purpose = "Discard the class result of a subobject assignment that returns by value."
clauses = ["class.copy.assign", "expr.call"]
mode = "run"
result = 42
*/
struct Cell {
  int n;
  Cell operator=(Cell x) { n = x.n + 1; return Cell{0}; }
};
struct Row { Cell c; };
int main() {
  Row a{}, b{{41}};
  a = b;
  return a.c.n;
}

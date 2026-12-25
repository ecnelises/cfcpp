/* cf-test
purpose = "A shared member type can require different parameter constructors for const and mutable source subobjects."
clauses = ["class.copy.assign", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Cell {
  int n;
  Cell() : n(0) {}
  Cell(Cell&) : n(17) {}
  Cell(const Cell&) : n(25) {}
  Cell& operator=(Cell v) { n = v.n; return *this; }
};
struct Row { Cell regular; mutable Cell changed; };
int main() {
  Row a{}, b{};
  a = b;
  return a.regular.n + a.changed.n;
}

/* cf-test
purpose = "C++20 can retry an implicit mutable copy after a deleted defaulted move has been ignored."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "run"
[cxx20]
result = 42
[cxx23]
mode = "diagnose"
code = "E.copy.deleted"
[cxx26]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Cell {
  int n;
  Cell() : n(0) {}
  Cell(Cell&) : n(42) {}
};
struct Row { Cell c; };
Row make(Row arg) { return arg; } // cf-fail
int main() { return make(Row{}).c.n; }

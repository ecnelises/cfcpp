/* cf-test
purpose = "An implicit copy uses every trailing default of a non-trivial nested member constructor."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Cell {
  int value;
  Cell() : value(0) {}
  Cell(const Cell&, int n = 6, int m = 7) : value(n * m) {}
};
struct Row { Cell cell; };
struct Table { Row row; };
int main() {
  Table a{};
  Table b(a);
  return b.row.cell.value;
}

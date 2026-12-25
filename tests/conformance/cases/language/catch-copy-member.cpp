/* cf-test
purpose = "Copy the exception object's member through the prepared array element constructors in a handler."
clauses = ["except.handle", "class.copy.ctor"]
mode = "run"
result = 42
*/
int next;
struct Cell {
  int n;
  Cell() : n(0) {}
  Cell(const Cell&, int v = ++next) : n(v * 14) {}
};
struct Row { Cell cells[2]; };
int main() {
  try {
    throw Row{};
  } catch (Row row) {
    return row.cells[0].n + row.cells[1].n;
  }
}

/* cf-test
purpose = "Evaluate trailing default arguments independently and in element order for a member array."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
int calls = 0;
struct Cell {
  int value;
  Cell() : value(0) {}
  Cell(const Cell&, int n = ++calls) : value(n) {}
};
struct Row { Cell slots[2][2]; };
int main() {
  Row a{};
  Row b = a;
  return 10 * b.slots[1][1].value + b.slots[0][1].value;
}

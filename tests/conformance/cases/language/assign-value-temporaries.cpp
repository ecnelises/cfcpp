/* cf-test
purpose = "Destroy each parameter copy before assigning the next subobject and preserve the original member array."
clauses = ["class.copy.assign", "class.temporary"]
mode = "run"
result = 42
*/
int trace;
struct Cell {
  int n;
  Cell() : n(0) {}
  Cell(const Cell&) : n(1) { trace = 10 * trace + 1; }
  Cell& operator=(Cell x) { trace = 10 * trace + 2; return *this; }
  ~Cell() { if (n) trace = 10 * trace + 3; }
};
struct Row { Cell c[2]; };
int main() {
  Row a{}, b{};
  a = b;
  return trace == 123123 ? 42 : 1;
}

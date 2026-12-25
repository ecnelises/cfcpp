/* cf-test
purpose = "Instantiate a dependent default when the specialization is copied, leaving unrelated defaults dormant."
clauses = ["class.copy.ctor", "temp.inst", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Good { static constexpr int number = 42; };
struct Bad {};
template<class T> struct Cell {
  int value;
  Cell() : value(0) {}
  Cell(const Cell&, int n = T::number) : value(n) {}
};
struct Holder { Cell<Good> cell; };
int main() {
  Cell<Bad> unused;
  Holder x{};
  Holder y = x;
  return y.cell.value;
}

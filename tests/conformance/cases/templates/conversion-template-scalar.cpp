/* cf-test
purpose = "Deduce several arithmetic targets from a single conversion template"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int x;
  template <class T> constexpr operator T() const { return static_cast<T>(x); }
};
constexpr X x{21};
static_assert(static_cast<long>(x) == 21);
int main() {
  int i = x;
  short s = x;
  return i + s;
}

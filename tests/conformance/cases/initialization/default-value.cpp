/* cf-test
purpose = "Value initialization zeroes members before invoking a defaulted default constructor."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
hosted = true
*/
struct T {
  int n;
  T() = default;
};
int main() {
  T t{};
  auto p = new T();
  int n = t.n + p->n;
  delete p;
  return n + 42;
}

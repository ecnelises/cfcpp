/* cf-test
purpose = "A function pointer requires no parameter or result class definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
using P = A<int> (*)(A<int>);
int main() {
  P p = nullptr;
  return p ? 1 : 42;
}

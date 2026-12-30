/* cf-test
purpose = "Check the value of a deduced array bound inside a discarded statement."
clauses = ["basic.def.odr", "expr.sizeof"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct A {
  static int v[];
};
template<class T> int A<T>::v[] = {1, 2};
int main() {
  if constexpr (false) {
    static_assert(sizeof(A<int>::v) == 3 * sizeof(int)); // cf-fail
  }
  return 42;
}

/* cf-test
purpose = "Complete a static array type when sizeof requires its bound."
clauses = ["basic.def.odr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int v[];
};
template<class T> int A<T>::v[] = {1, 2};
int main() {
  if constexpr (false) {
    static_assert(sizeof(A<int>::v) == 2 * sizeof(int));
  }
  return 42;
}

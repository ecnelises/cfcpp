/* cf-test
purpose = "Leave an unreferenced static member initializer uninstantiated."
clauses = ["temp.inst","temp.static"]
mode = "run"
result = 42
*/
struct Good {
  static constexpr int value = 42;
};
template <class T> struct S {
  static int x;
};
template <class T> int S<T>::x = T::value;
int main() {
  S<int> s;
  return S<Good>::x;
}

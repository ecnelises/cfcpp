/* cf-test
purpose = "Do not instantiate a non-constant static member initializer solely for a discarded read."
clauses = ["basic.def.odr", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
};
template<class T> int A<T>::n = T::bad;
int main() {
  if constexpr (false)
    return A<int>::n;
  return 42;
}

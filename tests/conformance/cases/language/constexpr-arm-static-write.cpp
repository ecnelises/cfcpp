/* cf-test
purpose = "Omit demand for a class template static member definition used by a discarded increment."
clauses = ["basic.def.odr", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
};
template<class T> int A<T>::n = T::bad;
int main() {
  if constexpr (false) {
    A<int>::n++;
  }
  return 42;
}

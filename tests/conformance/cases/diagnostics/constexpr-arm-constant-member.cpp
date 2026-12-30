/* cf-test
purpose = "Retain the definition needed for constant initialization of a const integral static member."
clauses = ["basic.def.odr", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  static const int n;
};
template<class T> const int A<T>::n = T::bad; // cf-fail
int main() {
  if constexpr (false)
    return A<int>::n;
  return 42;
}

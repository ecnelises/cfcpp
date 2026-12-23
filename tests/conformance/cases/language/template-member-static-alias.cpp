/* cf-test
purpose = "Resolve an unqualified class type alias in a static data initializer."
clauses = ["temp.static","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using I = T;
  static int n;
};
template <class T> int X<T>::n = I(42);
int main() { return X<short>::n; }

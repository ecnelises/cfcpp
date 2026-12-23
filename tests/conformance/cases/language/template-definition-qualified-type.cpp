/* cf-test
purpose = "Define a static object using a dependent type alias."
clauses = ["temp.static","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using Type = T;
  static Type y;
};
template <class T> typename X<T>::Type X<T>::y = 42;
int main() { return X<int>::y; }

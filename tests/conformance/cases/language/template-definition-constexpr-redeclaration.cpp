/* cf-test
purpose = "Accept a deprecated constexpr redeclaration of a templated member."
clauses = ["depr.static.constexpr","temp.static"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static constexpr int n = 42;
};
template <class T> constexpr int X<T>::n;
int main() { return X<int>::n; }

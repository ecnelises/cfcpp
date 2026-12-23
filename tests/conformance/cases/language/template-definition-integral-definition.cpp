/* cf-test
purpose = "Keep an in-class integral constant initializer when defining a template static member."
clauses = ["class.static.data","temp.static"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static const int n = 42;
};
template <class T> const int X<T>::n;
int main() { return *&X<int>::n; }

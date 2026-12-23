/* cf-test
purpose = "Look up an unqualified static member function in a static data initializer."
clauses = ["temp.static","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int n;
  static int get() { return 42; }
};
template <class T> int X<T>::n = get();
int main() { return X<int>::n; }

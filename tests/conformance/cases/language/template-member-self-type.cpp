/* cf-test
purpose = "Complete the enclosing class before defining its static object."
clauses = ["temp.static","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static X s;
  T x;
};
template <class T> X<T> X<T>::s{42};
int main() { return X<int>::s.x; }

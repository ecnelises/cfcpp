/* cf-test
purpose = "Retain the private access of a static data member in an external definition."
clauses = ["temp.static","class.access"]
mode = "run"
result = 42
*/
template <class T> class X {
  static const int n;

public:
  int get() { return n; }
};
template <class T> const int X<T>::n = 42;
int main() { return X<int>().get(); }

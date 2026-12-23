/* cf-test
purpose = "Reference another static member that is constant-initialized."
clauses = ["temp.static","basic.start.static"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int n;
  static int j;
};
template <class T> int X<T>::n = j + 2;
template <class T> int X<T>::j = 40;
int main() { return X<int>::n; }

/* cf-test
purpose = "Direct-initialize a class object defined as a static data member."
clauses = ["temp.static","dcl.init"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int i) : n(i) {}
};
template <class T> struct X {
  static V a;
};
template <class T> V X<T>::a(42);
int main() { return X<int>::a.n; }

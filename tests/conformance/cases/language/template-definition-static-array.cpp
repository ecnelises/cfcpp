/* cf-test
purpose = "Match a declared fixed bound on an out-of-class array definition."
clauses = ["temp.static","dcl.array"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static T a[2];
};
template <class T> T X<T>::a[2] = {20, 22};
int main() { return X<int>::a[0] + X<int>::a[1]; }

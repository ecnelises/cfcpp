/* cf-test
purpose = "Use the bound supplied by an out-of-class definition."
clauses = ["temp.static","dcl.array"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static T a[];
};
template <class T> T X<T>::a[2] = {20, 22};
static_assert(sizeof(X<int>::a) == sizeof(int) * 2);
int main() { return X<int>::a[0] + X<int>::a[1]; }

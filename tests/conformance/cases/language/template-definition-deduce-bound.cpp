/* cf-test
purpose = "Complete an array of unknown bound from a static member initializer."
clauses = ["temp.static","dcl.array"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int a[];
};
template <class T> int X<T>::a[] = {20, 22};
int main() { return X<int>::a[0] + X<int>::a[1]; }

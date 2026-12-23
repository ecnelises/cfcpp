/* cf-test
purpose = "Diagnose a substitution error in an odr-used static data definition."
clauses = ["temp.inst","temp.static"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct X {
  static int n;
};
template <class T> int X<T>::n = T::bad; // cf-fail
int main() { return X<int>::n; }

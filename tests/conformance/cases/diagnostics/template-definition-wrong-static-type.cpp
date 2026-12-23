/* cf-test
purpose = "Use the declared type when defining a static data member."
clauses = ["class.static.data","temp.static"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template <class T> struct X {
  static int n;
};
template <class T> char X<T>::n = 42; // cf-fail
int main() { return X<int>::n; }

/* cf-test
purpose = "Check the extent of an out-of-class definition of a bounded array."
clauses = ["temp.static","dcl.array"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template <class T> struct X {
  static T n[1];
};
template <class T> T X<T>::n[2] = {1, 2}; // cf-fail
int main() { return X<int>::n[0]; }

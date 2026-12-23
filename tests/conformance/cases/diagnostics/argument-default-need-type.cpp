/* cf-test
purpose = "An invalid nested type in a needed default argument is diagnosed"
clauses = ["temp.inst","dcl.fct.default"]
mode = "diagnose"
code = "E.lookup.type"
*/
template <class T>
int f(T, int y = sizeof(typename T::no_such_type)) { // cf-fail
  return y;
}
int main() { return f(0); }

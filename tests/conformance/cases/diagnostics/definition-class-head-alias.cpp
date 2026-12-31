/* cf-test
purpose = "Exclude the template parameter of an alias template."
clauses = ["basic.scope.temp"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  template<class get> using B = get;
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }

/* cf-test
purpose = "Exclude the template parameter of a forward-declared member class."
clauses = ["basic.scope.temp"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  template<class get> struct B;
  int h() { return get(42); } // cf-fail
};
int main() { return 42; }

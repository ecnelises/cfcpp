/* cf-test
purpose = "Exclude the template parameter of an adjacent member function."
clauses = ["basic.scope.temp"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  template<class get> int f() { return get(42); }
  int h() { return get(42); } // cf-fail
};
int main() { return 42; }

/* cf-test
purpose = "End the nested template parameter scope before the next enclosing member."
clauses = ["class.nest", "temp.mem.class"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  template<class get> struct B {
    int f() { return get(42); }
  };
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }

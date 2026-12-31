/* cf-test
purpose = "Check the fixed base of a nested class before instantiation."
clauses = ["class.member.lookup", "class.nest"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  static int other(int i) { return i; }
};
template<class T> struct A {
  struct C : B {
    int f() { return get(42); } // cf-fail
  };
};
int main() { return 42; }

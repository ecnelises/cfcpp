/* cf-test
purpose = "Reject a missing name after searching a fixed base."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  static int other(int i) { return i; }
};
template<class T> struct A : public B {
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }

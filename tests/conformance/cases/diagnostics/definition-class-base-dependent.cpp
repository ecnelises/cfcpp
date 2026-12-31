/* cf-test
purpose = "Do not search a dependent sibling for a fixed call."
clauses = ["class.member.lookup", "temp.dep"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {};
struct E {
  int get(int x) { return x; }
};
template<class T> struct A : B, T {
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }

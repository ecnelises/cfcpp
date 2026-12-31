/* cf-test
purpose = "Do not search an indirect base through a dependent specialization."
clauses = ["class.member.lookup", "temp.dep"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct D : B {};
template<class T> struct A : D<T> {
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }

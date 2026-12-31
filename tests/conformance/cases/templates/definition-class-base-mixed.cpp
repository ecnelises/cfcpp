/* cf-test
purpose = "Search a non-dependent sibling of a dependent base."
clauses = ["class.member.lookup", "temp.dep"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
struct E {};
template<class T> struct A : B, T {
  int f() { return get(42); }
};
int main() { return A<E>{}.f(); }

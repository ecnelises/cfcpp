/* cf-test
purpose = "Find a static member of a public base."
clauses = ["class.member.lookup", "temp.dep"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct A : public B {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }

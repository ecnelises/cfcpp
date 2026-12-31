/* cf-test
purpose = "Look up a member of a virtual base."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct A : virtual public B {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }

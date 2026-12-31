/* cf-test
purpose = "Find a member through private inheritance."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct A : private B {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }

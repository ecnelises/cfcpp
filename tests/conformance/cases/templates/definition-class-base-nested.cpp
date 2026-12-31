/* cf-test
purpose = "Search the base of the nested class."
clauses = ["class.member.lookup", "class.nest"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct A {
  struct C : B {
    int f() { return get(42); }
  };
};
int main() { return A<int>::C{}.f(); }

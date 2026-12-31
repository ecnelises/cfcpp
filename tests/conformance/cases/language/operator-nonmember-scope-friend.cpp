/* cf-test
purpose = "Prefer the enclosing class's hidden friend for a nested enum."
clauses = ["over.match.oper", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct A {
  bool operator==(const A &) const { return false; }
  int operator+(int) const { return 0; }
};
struct B {
  bool operator==(const B &) const { return false; }
  int operator+(int) const { return 0; }
};
struct S : A, B {
  enum E { k = 42 };
  friend constexpr bool operator==(E, int) { return true; }
  static constexpr int best() { return 42; }
  static int f() { return (k == 1) ? 42 : 0; }
};
int main() { return S::f(); }

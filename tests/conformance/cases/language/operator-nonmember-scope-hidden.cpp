/* cf-test
purpose = "Distinguish a hidden friend's result from built-in equality."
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
  friend bool operator==(E, int) { return false; }
  static int f() { return k == 42 ? 0 : 42; }
};
int main() { return S::f(); }

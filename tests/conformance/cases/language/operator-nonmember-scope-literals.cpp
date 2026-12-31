/* cf-test
purpose = "Keep arithmetic between built-in operands."
clauses = ["over.match.oper"]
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
  enum { k = 42 };
  static constexpr int best() { return 42; }
  static int f() { return (2 + 40 == 42) ? 42 : 0; }
};
int main() { return S::f(); }

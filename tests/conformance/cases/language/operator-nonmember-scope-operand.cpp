/* cf-test
purpose = "Use the operand class's member in another class's static function."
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
struct Val {
  constexpr bool operator==(Val) const { return true; }
};
struct S : A, B {
  enum { k = 42 };
  static constexpr int best() { return 42; }
  static int f() {
    Val x, y;
    return (x == y) ? 42 : 0;
  }
};
int main() { return S::f(); }

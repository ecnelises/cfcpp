/* cf-test
purpose = "Compare a nested enum with an inherited constant expression."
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
struct Base {
  static constexpr int best() { return 42; }
};
struct S : A, B, Base {
  enum { k = 42 };
  static_assert(k == best());
};
int main() { return 42; }

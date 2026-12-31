/* cf-test
purpose = "Find an operator in an associated namespace during a class assertion."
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
namespace N {
struct X {};
constexpr bool operator==(X, X) { return true; }
} // namespace N
struct S : A, B {
  static_assert(N::X{} == N::X{});
};
int main() { return 42; }

/* cf-test
purpose = "Keep a braced expression in the exception specification of a function parameter."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B {
  A a;
};
struct C {
  B b;
};
template<int> struct Holder {};
int main() {
  int f(int(int) noexcept(sizeof(A{1}) > 0));
  static_assert(__is_same(decltype(&f), decltype(f) *));
  return 42;
}

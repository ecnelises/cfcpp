/* cf-test
purpose = "Keep a braced expression inside the bound of an array declarator."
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
  int f(int (*)[sizeof(A{1})]);
  static_assert(__is_same(decltype(&f), decltype(f) *));
  return 42;
}

/* cf-test
purpose = "Preserve nested function parameters through adjustment."
clauses = ["dcl.ambig.res", "dcl.fct"]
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

int main() {
  C c(B(A()));
  static_assert(__is_same(decltype(c), C(B (*)(A (*)()))));
  return 42;
}

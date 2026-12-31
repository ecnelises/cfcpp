/* cf-test
purpose = "Keep the declaration when an empty argument list denotes a function type."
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
  B b(A());
  static_assert(__is_same(decltype(b), B(A (*)())));
  return 42;
}

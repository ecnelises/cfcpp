/* cf-test
purpose = "Take a pointer to an inherited static member function."
clauses = ["class.access.base", "expr.unary.op"]
mode = "run"
result = 42
*/
struct A {
protected:
  static int f() { return 42; }
};
struct B : A {
  friend struct F;
};
struct F {
  static auto ptr() { return &B::f; }
};
int main() { return F::ptr()(); }

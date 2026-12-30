/* cf-test
purpose = "Form a pointer to a protected static data member."
clauses = ["class.access.base", "expr.unary.op"]
mode = "run"
result = 42
*/
struct A {
protected:
  static inline int n = 42;
};
struct B : A {
  friend struct F;
};
struct F {
  static auto ptr() { return &B::n; }
};
int main() { return *F::ptr(); }

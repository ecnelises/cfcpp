/* cf-test
purpose = "Calling a pointer to a virtual member uses the final overriding method."
clauses = ["class.mi","expr.mptr.oper","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  virtual ~V() = default;
  virtual int f() { return 1; }
};
struct A : virtual V {
  int k = 41;
  int f() override { return k + 1; }
};
struct B : virtual V {};
struct D : A, B {};
int main() {
  D d;
  auto fn = &V::f;
  V &v = d;
  return (v.*fn)();
}

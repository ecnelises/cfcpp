/* cf-test
purpose = "The overrider can access a second virtual base through an adjusted receiver."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct X {
  virtual int get() = 0;
};
struct A : virtual X, virtual V {
  int get() override { return n; }
};
struct B : virtual X, virtual V {};
struct D : B, A {};
int main() {
  D d;
  X *p = &d;
  return p->get();
}

/* cf-test
purpose = "A secondary virtual table nested inside a shared root reaches the final override."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct A {
  virtual int f() { return 1; }
};
struct B {
  virtual int g() { return 2; }
};
struct V : A, B {};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  int k = 42;
  int g() override { return k; }
};
int main() {
  D d;
  B *b = &d;
  return b->g();
}

/* cf-test
purpose = "Construction dispatch adjusts from one shared subobject to another."
clauses = ["class.mi","class.cdtor"]
mode = "run"
result = 42
*/
int value = 0;
struct V {
  virtual int f() { return 1; }
  int h() { return f(); }
};
struct W : virtual V {
  int n = 42;
  int f() override { return n; }
  W() { value = h(); }
};
struct A : virtual W {};
struct D : A {
  int k[6];
};
int main() {
  D d;
  return value;
}

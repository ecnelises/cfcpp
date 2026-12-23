/* cf-test
purpose = "Conversion to void pointer recovers the class under construction or destruction."
clauses = ["class.mi","class.cdtor","expr.dynamic.cast"]
mode = "run"
result = 42
*/
int n = 0;
struct V {
  virtual ~V() = default;
};
struct A : virtual V {
  A() {
    V *v = this;
    if (dynamic_cast<void *>(v) == this)
      n += 22;
  }
  ~A() {
    V *v = this;
    if (dynamic_cast<void *>(v) == this)
      n += 20;
  }
};
struct D : A {
  int k[2];
};
int main() {
  {
    D d;
  }
  return n;
}

/* cf-test
purpose = "Check a leading return type in the out-of-line friend class context."
clauses = ["class.friend", "class.access"]
mode = "run"
result = 42
*/
struct F;
struct A {
protected:
  using I = int;
};
struct B : A {
  friend struct F;
};
struct F {
  static int read();
};
B::I F::read() { return 42; }
int main() { return F::read(); }

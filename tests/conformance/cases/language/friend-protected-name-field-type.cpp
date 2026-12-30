/* cf-test
purpose = "Use the protected alias as the type of a field in the friend."
clauses = ["class.access.base", "class.friend"]
mode = "run"
result = 42
*/
struct F;
struct A {
protected:
  using I = int;
  struct X {
    int i;
  };
  static inline int n = 42;
  static int get() { return 42; }
  enum { V = 42 };
  int field = 42;
};
struct B : A {
  friend struct F;
};
struct F {
  B::I n = 42;
};
int main() { return F{}.n; }

/* cf-test
purpose = "Access an enumerator through a friend of the derived class."
clauses = ["class.access.base", "dcl.enum"]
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
  static int f() { return B::V; }
};
int main() { return F::f(); }

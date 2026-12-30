/* cf-test
purpose = "Check a dependent type requirement in the friend class."
clauses = ["class.friend", "expr.prim.req"]
mode = "run"
result = 42
*/
struct F;
struct A {
protected:
  using I = int;
  struct N {
    int x;
  };
};
struct B : A {
  friend struct F;
};
struct F {
  template<class T> static int f() {
    return requires { typename T::I; } ? 42 : 1;
  }
};
int main() { return F::f<B>(); }

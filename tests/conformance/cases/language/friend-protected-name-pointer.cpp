/* cf-test
purpose = "Form a member pointer using the granting class as qualifier."
clauses = ["class.access.base", "class.protected"]
mode = "run"
result = 42
*/
struct A {
protected:
  int n = 42;
};
struct B : A {
  friend struct F;
};
struct F {
  static int f() {
    auto p = &B::n;
    return B{}.*p;
  }
};
int main() { return F::f(); }

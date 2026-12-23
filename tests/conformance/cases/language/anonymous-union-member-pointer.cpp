/* cf-test
purpose = "Apply a data member pointer relative to the enclosing class."
clauses = ["class.union.anon","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct S {
  int a;
  union {
    int i;
    int b;
  };
};
int main() {
  S v{.a = 2, .b = 40};
  int S::*p = &S::b;
  return v.a + v.*p;
}

/* cf-test
purpose = "Compare equal variant pointers and read the one denoting the active member."
clauses = ["class.union.anon","expr.eq"]
mode = "run"
result = 42
*/
struct A {
  union {
    int a;
    int b;
  };
};
int main() {
  A v{.b = 42};
  int A::*p = &A::a;
  int A::*q = &A::b;
  return p == q ? v.*q : 1;
}

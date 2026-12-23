/* cf-test
purpose = "Compare member pointers by storage slot without losing the selected variant."
clauses = ["class.union.anon","expr.eq"]
mode = "run"
result = 42
*/
struct S {
  int x;
  union {
    int a;
    int b;
  };
};
static_assert(&S::a == &S::b);
static_assert(&S::x != &S::b);
int main() {
  S s{.x = 2, .b = 40};
  int S::*p = &S::b;
  return (s.*p) + s.x;
}

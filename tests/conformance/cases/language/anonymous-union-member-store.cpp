/* cf-test
purpose = "Write a live injected member through a pointer to member."
clauses = ["class.union.anon","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A {
  int a;
  union {
    long x;
    int y;
  };
};
int main() {
  A v{.a = 1, .y = 2};
  auto p = &A::y;
  v.*p = 40;
  return v.y + 2;
}

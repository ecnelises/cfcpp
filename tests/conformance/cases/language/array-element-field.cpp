/* cf-test
purpose = "Honor element alignment inside a record containing the earlier array alias."
clauses = ["basic.types", "dcl.align"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
struct alignas(16) S {
  int i;
};
struct C {
  char m;
  A a;
};
static_assert(alignof(C) == alignof(S));
int main() {
  C c{};
  c.a[1].i = 42;
  return c.a[1].i;
}

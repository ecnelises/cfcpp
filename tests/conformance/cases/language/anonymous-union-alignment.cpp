/* cf-test
purpose = "Propagate an alignment specified on a variant to the enclosing class."
clauses = ["class.union.anon","dcl.align"]
mode = "run"
result = 42
*/
struct S {
  union {
    alignas(16) int i;
    int j;
  };
};
static_assert(alignof(S) == 16);
int main() {
  S a{.i = 42};
  return a.i;
}

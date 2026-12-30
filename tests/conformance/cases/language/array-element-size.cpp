/* cf-test
purpose = "Recover the size and initialize elements through an earlier array alias."
clauses = ["basic.types", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
struct alignas(16) S {
  int i;
};
static_assert(sizeof(A) == 2 * sizeof(S));
int main() {
  A a{{42}};
  return a[0].i;
}

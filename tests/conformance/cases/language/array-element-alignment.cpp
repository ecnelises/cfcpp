/* cf-test
purpose = "Use the element alignment even for an unknown-bound array."
clauses = ["basic.types", "expr.alignof"]
mode = "run"
result = 42
*/
struct S;
using A = S[];
struct alignas(16) S {
  int i;
};
static_assert(alignof(A) == alignof(S));
int main() { return 42; }

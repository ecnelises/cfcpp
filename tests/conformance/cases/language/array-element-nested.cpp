/* cf-test
purpose = "Recompute each dimension when its class element is completed."
clauses = ["basic.types", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
using B = A[3];
struct alignas(16) S {
  int i;
};
static_assert(sizeof(B) == 6 * sizeof(S));
int main() { return 42; }

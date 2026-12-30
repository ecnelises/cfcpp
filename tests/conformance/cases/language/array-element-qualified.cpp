/* cf-test
purpose = "Update the alignment of an array of const elements."
clauses = ["basic.types", "expr.alignof"]
mode = "run"
result = 42
*/
struct S;
using A = const S[2];
struct alignas(16) S {
  int i;
};
static_assert(alignof(A) == alignof(S));
int main() {
  A a{{42}, {0}};
  return a[0].i;
}

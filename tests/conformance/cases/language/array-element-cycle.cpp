/* cf-test
purpose = "Use a pointer to an array of the current class without recursive layout."
clauses = ["basic.types", "dcl.array"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
struct S {
  A *p;
  int n;
};
static_assert(sizeof(A) == 2 * sizeof(S));
int main() { return 42; }

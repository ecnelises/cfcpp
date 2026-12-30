/* cf-test
purpose = "Inspect the result of an unevaluated array pointer call."
clauses = ["basic.types", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
A *un();
struct alignas(16) S {
  int i;
};
int main() { return sizeof(*un()) == 2 * sizeof(S) ? 42 : 0; }

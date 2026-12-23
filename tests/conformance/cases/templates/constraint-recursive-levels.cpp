/* cf-test
purpose = "Re-enter a constraint with distinct non-type arguments."
clauses = ["temp.constr.atomic", "temp.constr.constr", "expr.prim.req"]
mode = "run"
result = 42
*/
template <int N> struct Level {};
template <int N>
  requires(N == 0 || requires { walk(Level<N - 1>{}); })
int walk(Level<N>) {
  return 38 + N;
}
int main() { return walk(Level<4>{}); }

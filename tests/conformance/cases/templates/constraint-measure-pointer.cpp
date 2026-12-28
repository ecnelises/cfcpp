/* cf-test
purpose = "A pointer argument supplies a known pointer type independently of the pointee."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
inline int v = 4;
template<int V>
concept Count = (V > 0);
template<int *N>
int f()
  requires Count<sizeof(N)>
{
  return 1;
}
template<int *N>
int f()
  requires(Count<sizeof(int *)> && true)
{
  return 42;
}
int main() { return f<&v>(); }

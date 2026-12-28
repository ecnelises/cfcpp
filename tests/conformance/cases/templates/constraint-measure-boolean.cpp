/* cf-test
purpose = "Use the size of the declared boolean type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<bool N>
int f()
  requires Count<sizeof(N)>
{
  return 1;
}
template<bool N>
int f()
  requires(Count<sizeof(bool)> && true)
{
  return 42;
}
int main() { return f<true>(); }

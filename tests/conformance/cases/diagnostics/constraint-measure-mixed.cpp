/* cf-test
purpose = "An operand with a placeholder type keeps the arithmetic expression dependent."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N, auto M>
int f()
  requires Count<sizeof(N + M)>
{
  return 1;
}
template<int N, auto M>
int f()
  requires(Count<sizeof(int)> && true)
{
  return 42;
}
int main() {
  return f<4, 5>(); // cf-fail
}

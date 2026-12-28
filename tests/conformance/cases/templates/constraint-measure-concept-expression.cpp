/* cf-test
purpose = "Operators in a composed argument use the concept parameter type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N>
concept Via = Count<sizeof(N * 2 + 1)>;
template<int N>
int f()
  requires Via<N>
{
  return 1;
}
template<int N>
int f()
  requires(Count<sizeof(int)> && true)
{
  return 42;
}
int main() { return f<4>(); }

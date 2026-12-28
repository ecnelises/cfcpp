/* cf-test
purpose = "The declared type of an integer parameter fixes its size before substitution."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N>
int f()
  requires Count<sizeof(N)>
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

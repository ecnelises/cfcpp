/* cf-test
purpose = "Only the operand belongs to sizeof in a larger expression."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N>
int f()
  requires Count<sizeof(N) + 1>
{
  return 1;
}
template<int N>
int f()
  requires(Count<sizeof(int) + 1> && true)
{
  return 42;
}
int main() { return f<4>(); }

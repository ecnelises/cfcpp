/* cf-test
purpose = "The parameter of a named concept hides an enclosing declaration."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
inline constexpr int N = 4;
template<int V>
concept Count = (V > 0);
template<int N>
concept Via = Count<sizeof(N)>;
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

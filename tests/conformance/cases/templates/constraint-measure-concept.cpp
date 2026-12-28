/* cf-test
purpose = "A named concept can supply the fixed type of its own parameter."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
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

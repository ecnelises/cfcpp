/* cf-test
purpose = "A nondependent alias determines the declared type of a parameter."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
using Alias = int;
template<int V>
concept Count = (V > 0);
template<Alias N>
int f()
  requires Count<sizeof(N)>
{
  return 1;
}
template<Alias N>
int f()
  requires(Count<4> && true)
{
  return 42;
}
int main() { return f<4>(); }

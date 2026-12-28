/* cf-test
purpose = "An enumeration is a fixed parameter type in a composed mapping."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
enum class E { v = 4 };
template<int V>
concept Count = (V > 0);
template<E N>
concept Via = Count<sizeof(N)>;
template<E N>
int f()
  requires Via<N>
{
  return 1;
}
template<E N>
int f()
  requires(Count<sizeof(E)> && true)
{
  return 42;
}
int main() { return f<E::v>(); }

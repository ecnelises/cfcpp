/* cf-test
purpose = "Keep the dependence of an auto parameter through a concept application."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<auto N>
concept Via = Count<sizeof(N)>;
template<auto N>
int f()
  requires Via<N>
{
  return 1;
}
template<auto N>
int f()
  requires(Count<sizeof(int)> && true)
{
  return 42;
}
int main() {
  return f<4>(); // cf-fail
}

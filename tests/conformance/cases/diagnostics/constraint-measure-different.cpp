/* cf-test
purpose = "Two unequal sizes produce separate converted arguments."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
  requires(Count<sizeof(short)> && true)
{
  return 42;
}
int main() {
  return f<4>(); // cf-fail
}

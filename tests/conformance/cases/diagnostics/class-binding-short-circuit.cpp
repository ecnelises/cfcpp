/* cf-test
purpose = "A short-circuited logical operand is still potentially evaluated."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T>
int f(T a, int x = true || a) // cf-fail
{
  return x + 41;
}
int main() { return f(1); }

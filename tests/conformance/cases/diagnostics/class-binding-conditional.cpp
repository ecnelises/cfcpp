/* cf-test
purpose = "An unselected conditional operand remains potentially evaluated."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T>
int f(T a, int x = true ? 42 : a) // cf-fail
{
  return x;
}
int main() { return f(1); }

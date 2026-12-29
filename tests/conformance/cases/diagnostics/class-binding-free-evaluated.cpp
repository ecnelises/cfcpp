/* cf-test
purpose = "A free function default may not read a prior parameter."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T>
int f(T x, int y = x) // cf-fail
{
  return y;
}
int main() { return f(42); }

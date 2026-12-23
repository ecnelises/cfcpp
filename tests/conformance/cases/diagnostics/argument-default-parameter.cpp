/* cf-test
purpose = "Using a parameter directly is ill-formed even with a supplied argument"
clauses = ["temp.inst","dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template <class T> int f(T x, int y = x) { // cf-fail
  return y;
}
int main() { return f(1, 42); }

/* cf-test
purpose = "A discarded non-volatile local glvalue need not be read or odr-used."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
int f(int k) { return k; }
int main() {
  int n;
  int f(int = (n, 42));
  return f();
}

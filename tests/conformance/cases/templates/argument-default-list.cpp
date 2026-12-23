/* cf-test
purpose = "A braced default argument initializes both aggregate elements"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int a, b;
};
template <class T> int f(T v, X x = {40, 2}) { return x.a + x.b; }
int main() { return f(0); }

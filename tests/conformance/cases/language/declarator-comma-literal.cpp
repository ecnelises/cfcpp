/* cf-test
purpose = "A second literal argument rules out a function declaration"
clauses = ["dcl.ambig.res","dcl.fct","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
struct P {
  int n;
  explicit P(int v) : n(v) {}
};
struct X {
  int value;
  X(P a, int b) : value(a.n + b) {}
};
int main() {
  int n = 40;
  X x(P(n), 2);
  return x.value;
}

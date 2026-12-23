/* cf-test
purpose = "Ellipsis after an ambiguous first parameter declares a variadic function"
clauses = ["dcl.ambig.res","dcl.fct","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
struct P {
  int n;
};
int first(P p, ...) { return p.n; }
int main() {
  int arg = 0;
  int first(P(arg), ...);
  return first(P{42}, 1);
}

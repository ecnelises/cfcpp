/* cf-test
purpose = "A later type keeps the declaration interpretation of parentheses"
clauses = ["dcl.ambig.res","dcl.fct","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
struct P {
  int n;
};
int eval(P p, int b) { return p.n + b; }
int main() {
  int arg = 0;
  int eval(P(arg), int);
  return eval(P{40}, 2);
}

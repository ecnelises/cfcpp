/* cf-test
purpose = "Call a factory returning a pointer to a function typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
typedef F *Factory();
int inc(int n) { return n + 1; }
F *make() { return inc; }
int main() {
  Factory *p = make;
  return p()(41);
}

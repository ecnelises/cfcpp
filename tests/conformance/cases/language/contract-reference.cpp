/* cf-test
purpose = "Retain the identity of a returned reference across a postcondition."
clauses = ["dcl.contract.res", "expr.call"]
mode = "run"
result = 42
years = [26]
*/
auto f(int &n) -> int &post(r : &r == &n) { return n; }
int main() {
  int n = 41;
  return ++f(n);
}

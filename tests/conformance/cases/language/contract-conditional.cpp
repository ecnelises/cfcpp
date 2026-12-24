/* cf-test
purpose = "Conditional expressions can supply complete predicates."
clauses = ["dcl.contract.func", "expr.cond"]
mode = "run"
result = 42
years = [26]
*/
int f(int n) pre(n == 1 ? true : false) post(r : r > 0 ? true : false) {
  return n + 41;
}
int main() { return f(1); }

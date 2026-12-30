/* cf-test
purpose = "Keep named static_cast from reinterpreting an object pointer."
clauses = ["expr.cast", "expr.static.cast"]
mode = "diagnose"
code = "E.sema"
*/
int x;
using Word = unsigned long long;
int main() {
  auto u = static_cast<Word>(&x); // cf-fail
  return 42;
}

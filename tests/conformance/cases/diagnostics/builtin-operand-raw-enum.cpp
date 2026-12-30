/* cf-test
purpose = "Built-in prefix increment rejects an unscoped enumeration."
clauses = ["over.built", "expr.pre.incr"]
mode = "diagnose"
code = "E.sema"
*/
enum E { zero, one };
int main() {
  E x = zero;
  ++x; // cf-fail
  return 42;
}

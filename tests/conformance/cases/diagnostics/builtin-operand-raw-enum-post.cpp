/* cf-test
purpose = "Built-in postfix decrement rejects an unscoped enumeration."
clauses = ["over.built", "expr.post.incr"]
mode = "diagnose"
code = "E.sema"
*/
enum E { zero, one };
int main() {
  E x = zero;
  x--; // cf-fail
  return 42;
}

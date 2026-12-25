/* cf-test
purpose = "A function-try-block handler cannot redeclare a function parameter"
clauses = ["except.handle", "basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int f(int n) try {
  throw n;
} catch (int n) { // cf-fail
  return n;
}

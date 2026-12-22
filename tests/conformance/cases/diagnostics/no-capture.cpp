/* cf-test
purpose = "A lambda without captures cannot odr-use an enclosing automatic parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f(int n) {
    return [] { return n; }(); // cf-fail
}

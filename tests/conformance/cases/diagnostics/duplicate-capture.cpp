/* cf-test
purpose = "Two simple captures cannot name the same entity."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
int f(int n) {
    return [n, n] { return n; }(); // cf-fail
}

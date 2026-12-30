/* cf-test
purpose = "A namespace lambda can introduce a name with an init-capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int n = 40;
auto f = [a = n + 2] { return a; };
int main() { return f(); }

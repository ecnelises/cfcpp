/* cf-test
purpose = "Updating a reference capture updates the original object."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
    int n = 6;
    auto apply = [&](auto v) { n *= v; };
    apply(7);
    return n;
}

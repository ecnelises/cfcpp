/* cf-test
purpose = "A by-value init-capture stores a distinct modifiable object in a mutable closure."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
    int n = 40;
    auto step = [v = n]() mutable { return ++v; };
    if (step() != 41 || n != 40) return 1;
    return step();
}

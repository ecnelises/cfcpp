/* cf-test
purpose = "Deduce a generic lambda's named type parameter alongside a fixed parameter."
clauses = ["expr.prim.lambda.closure", "temp.deduct.call"]
mode = "run"
result = 42
*/
constexpr int run() {
    auto f = []<class T>(T n, int m) { return n + m; };
    return f(40, 2);
}
static_assert(run() == 42);
int main() { return run(); }

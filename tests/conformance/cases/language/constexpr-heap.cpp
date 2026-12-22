/* cf-test
purpose = "Temporary dynamic storage may participate in a constant expression when released within it."
clauses = ["expr.const","expr.new","expr.delete"]
mode = "constexpr"
*/
constexpr int sum() {
    int* v = new int[2]{};
    v[0] = 19;
    v[1] = 23;
    int s = v[0] + v[1];
    delete[] v;
    return s;
}
static_assert(sum() == 42);

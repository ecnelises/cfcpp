/* cf-test
purpose = "Executing a throw expression prevents constant evaluation in C++20 and C++23 even if caught."
clauses = ["expr.const","expr.throw"]
mode = "diagnose"
years = [20,23]
code = "E.constexpr"
*/
constexpr int lookup(int x) {
    try { if (x < 0) throw -x; return x; } // cf-fail
    catch (int value) { return value; }
}
static_assert(lookup(-42) == 42);

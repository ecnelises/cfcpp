/* cf-test
purpose = "C++26 permits a throw whose exception is handled during the same constant evaluation."
clauses = ["expr.const","except.throw"]
mode = "constexpr"
years = [26]
*/
constexpr int lookup(int x) {
    try { if (x < 0) throw -x; return x; }
    catch (int value) { return value; }
}
static_assert(lookup(-42) == 42);

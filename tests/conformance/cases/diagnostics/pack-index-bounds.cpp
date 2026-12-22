/* cf-test
purpose = "The value of a C++26 pack index must be strictly less than the number of elements."
clauses = ["expr.prim.pack.index"]
mode = "diagnose"
code = "E.template.pack.index"
years = [26]
*/
template<class... T> constexpr int invalid(T... xs) {
    return xs...[2]; // cf-fail
}
constexpr int value = invalid(10, 20);

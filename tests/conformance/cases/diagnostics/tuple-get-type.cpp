/* cf-test
purpose = "Type-based tuple access requires the requested type to occur exactly once."
clauses = ["tuple.elem"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <tuple>
int f() {
    std::tuple<int,int> t{1,2};
    return std::get<int>(t); // cf-fail
}

/* cf-test
purpose = "Copy construction of a unique owner is explicitly deleted."
clauses = ["unique.ptr.single"]
mode = "diagnose"
code = "E.copy.deleted"
*/
#include <memory>
void f() {
    std::unique_ptr<int> p;
    auto copy = p; // cf-fail
}

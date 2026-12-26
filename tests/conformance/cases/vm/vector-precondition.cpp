/* cf-test
purpose = "Indexing a vector at its size violates a precondition even when the reserved allocation is larger."
clauses = ["sequence.reqmts","vector.capacity"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <vector>
int main() {
    std::vector<int> v{20,22};
    v.reserve(8);
    return v[2]; // cf-fail
}

/* cf-test
purpose = "Require a valid alignment for allocating new."
clauses = ["new.delete.single","new.delete.array"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <new>
int main() { auto p = ::operator new(16, std::align_val_t(3)); } // cf-fail

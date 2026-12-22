/* cf-test
purpose = "Placement storage must meet the alignment requirement of the newly created object."
clauses = ["basic.align","expr.new"]
mode = "vm-ub"
code = "E.vm.ub.alignment"
*/
#include <new>
int main() {
    alignas(int) unsigned char buffer[sizeof(int)+1]{};
    int* p=::new(buffer+1) int(42); // cf-fail
    return *p;
}

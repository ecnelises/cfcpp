/* cf-test
purpose = "The storage for the operand of a delete-expression was already deallocated."
clauses = ["expr.delete","basic.stc.dynamic.deallocation"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
int main() {
    int* p = new int(4);
    delete p;
    delete p; // cf-fail
}

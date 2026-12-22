/* cf-test
purpose = "Array delete cannot deallocate storage obtained with a scalar new-expression."
clauses = ["expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
int main() {
    int* p = new int(4);
    delete[] p; // cf-fail
}

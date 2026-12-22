/* cf-test
purpose = "Indirection through the pointer after deallocation is undefined."
clauses = ["basic.life","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
int main() {
    int* p = new int(4);
    delete p;
    return *p; // cf-fail
}

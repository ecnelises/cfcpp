/* cf-test
purpose = "An evaluated indirection followed by a load cannot use a null pointer."
clauses = ["expr.unary.op"]
mode = "vm-ub"
code = "E.vm.ub.null"
*/
int main() {
    int* p = nullptr;
    return *p; // cf-fail
}

/* cf-test
purpose = "Pointer arithmetic cannot form a pointer beyond the one-past endpoint."
clauses = ["expr.add"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int main() {
    int a[3]{};
    int* p = a + 4; // cf-fail
    return p == a;
}

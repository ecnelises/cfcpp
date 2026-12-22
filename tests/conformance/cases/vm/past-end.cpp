/* cf-test
purpose = "A pointer one past an array is not dereferenceable."
clauses = ["expr.sub","expr.add"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int main() {
    int a[] = {4, 5};
    return a[2]; // cf-fail
}

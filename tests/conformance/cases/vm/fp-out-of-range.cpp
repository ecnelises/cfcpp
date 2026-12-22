/* cf-test
purpose = "The truncated finite floating value is outside the range of int on the VM target."
clauses = ["conv.fpint"]
mode = "vm-ub"
code = "E.vm.ub.conversion"
*/
int main() {
    double n = 1e100;
    return static_cast<int>(n); // cf-fail
}

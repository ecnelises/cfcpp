/* cf-test
purpose = "Reading an ordinary uninitialized automatic int changes classification in C++26."
clauses = ["basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
    int value;
    return value; // cf-fail
}

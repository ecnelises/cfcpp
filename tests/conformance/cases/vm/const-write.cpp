/* cf-test
purpose = "Casting away constness cannot make a const object modifiable."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
int main() {
    const int x = 1;
    const_cast<int&>(x) = 3; // cf-fail
}

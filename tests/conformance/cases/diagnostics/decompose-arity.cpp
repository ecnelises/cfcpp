/* cf-test
purpose = "The number of non-pack bindings must match the number of array elements."
clauses = ["dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.arity"
*/
int f() {
    int a[2]{};
    auto [x] = a; // cf-fail
    return 1;
}

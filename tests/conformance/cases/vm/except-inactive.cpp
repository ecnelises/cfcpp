/* cf-test
purpose = "A rethrow with no currently handled exception invokes terminate."
clauses = ["expr.throw","except.terminate"]
mode = "vm-policy"
code = "E.vm.terminate"
*/
int main() {
    throw; // cf-fail
}

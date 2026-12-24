/* cf-test
purpose = "Default enforcement terminates execution at the assertion."
clauses = ["basic.contract.eval", "stmt.contract.assert"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
int main() {
  contract_assert(false); // cf-fail
}

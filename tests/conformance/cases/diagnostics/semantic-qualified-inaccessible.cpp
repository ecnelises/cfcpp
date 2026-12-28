/* cf-test
purpose = "Reject a call whose associated requirement tries to read a private member of a dependent specialization."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_inaccessible.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_qualified_inaccessible;
int main() {
  return read<int>(); // cf-fail
}

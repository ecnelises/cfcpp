/* cf-test
purpose = "An inline call does not publish the primary selected by deduction."
clauses = ["module.interface", "temp.over", "over.match"]
units = ["units/selected_private_hidden.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import selected_private_hidden;
int main() {
  return inc(41); // cf-fail
}

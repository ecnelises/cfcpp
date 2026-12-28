/* cf-test
purpose = "An explicit template-id in an inline function does not export the primary."
clauses = ["module.interface", "temp.over", "over.match"]
units = ["units/selected_private_missing.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import selected_private_missing;
int main() {
  return add<2>(40); // cf-fail
}

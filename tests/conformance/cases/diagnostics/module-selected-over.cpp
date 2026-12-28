/* cf-test
purpose = "An ordinary call recorded in a provider does not make its private overload visible."
clauses = ["module.interface", "temp.over", "over.match"]
units = ["units/selected_private_over.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import selected_private_over;
int main() {
  return pick(42L); // cf-fail
}

/* cf-test
purpose = "A reachable private specialization must not join the importer's ordinary overload set."
clauses = ["module.interface", "temp.over", "over.match"]
units = ["units/selected_private_overload.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import selected_private_overload;
int main() {
  return f(40); // cf-fail
}

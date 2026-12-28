/* cf-test
purpose = "An argument in a resolved template-id does not export the provider's record name."
clauses = ["module.interface", "temp.over", "over.match"]
units = ["units/selected_private_private_record.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import selected_private_private_record;
int main() {
  return sizeof(Payload); // cf-fail
}

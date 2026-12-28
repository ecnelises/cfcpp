/* cf-test
purpose = "Reject a placement allocation form declared only in the provider's private global module fragment."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_placement.cppm"]
mode = "diagnose"
code = "E.new.overload"
*/
import implicit_storage_placement;
int main() {
  int n = 0;
  new (&n) int(42); // cf-fail
  return n;
}

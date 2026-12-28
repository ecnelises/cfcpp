/* cf-test
purpose = "Implicit allocation functions do not make the provider's private nothrow constant visible."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_pno.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import implicit_storage_pno;
int main() {
  int *p = new (std::nothrow) int(42); // cf-fail
  delete p;
  return 42;
}

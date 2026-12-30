/* cf-test
purpose = "Do not leak a non-exported header function alongside a using-declaration."
clauses = ["module.reach", "basic.lookup.qual"]
units = ["units/module_fragment_api.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import module_fragment_api;
int main() {
  return api::hidden(); // cf-fail
}

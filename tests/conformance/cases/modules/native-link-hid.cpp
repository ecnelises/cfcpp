/* cf-test
purpose = "Keep the private helper and public entry point in one module."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_hid.cppm"]
mode = "run"
result = 42
*/
import named.hid;
int main() { return public_api(41); }

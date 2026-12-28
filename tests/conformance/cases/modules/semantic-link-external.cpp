/* cf-test
purpose = "Link C and C++ functions and data through exported using-declarations."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_external.cppm"]
mode = "run"
result = 42
*/
import semantic_link_external;
int main() { return api::add(api::twice(api::input)); }

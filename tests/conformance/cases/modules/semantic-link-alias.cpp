/* cf-test
purpose = "Expose an alias for a hidden record without exporting the record name."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_link_alias;
int main() { return item{42}.x; }

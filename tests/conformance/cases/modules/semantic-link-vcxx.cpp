/* cf-test
purpose = "Instantiate a variable template through an exported binding."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_vcxx.cppm"]
mode = "run"
result = 42
*/
import semantic_link_vcxx;
int main() { return item<int>; }

/* cf-test
purpose = "Combine functions introduced from distinct namespaces into one overload set."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_split.cppm"]
mode = "run"
result = 42
*/
import semantic_using_split;
int main() { return API::run(1); }

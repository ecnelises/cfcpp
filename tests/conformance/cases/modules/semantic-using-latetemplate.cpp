/* cf-test
purpose = "An earlier template becomes visible through a using-declaration only at its introduction."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_latetemplate.cppm"]
mode = "run"
result = 42
*/
import semantic_using_latetemplate;
int main() { return API::run(1); }

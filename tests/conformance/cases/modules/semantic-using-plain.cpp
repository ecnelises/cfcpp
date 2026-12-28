/* cf-test
purpose = "An exported using-declaration retains the overloads present at its declaration."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_plain.cppm"]
mode = "run"
result = 42
*/
import semantic_using_plain;
int main() { return API::pick(1); }

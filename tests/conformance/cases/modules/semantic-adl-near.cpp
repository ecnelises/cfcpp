/* cf-test
purpose = "Stop ordinary lookup in the first namespace with a declaration, even for a worse conversion."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.unqual"]
units = ["units/semantic_adl_near.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_near;

int main() { return API::run(1); }

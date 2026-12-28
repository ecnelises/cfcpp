/* cf-test
purpose = "A nearer function template hides the sole non-template in an outer namespace."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.unqual"]
units = ["units/semantic_adl_hiding.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_hiding;

int main() { return API::run(1); }

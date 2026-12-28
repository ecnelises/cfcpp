/* cf-test
purpose = "An overload set in the nearest scope hides an outer function of the same signature."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.unqual"]
units = ["units/semantic_adl_overloads.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_overloads;

int main() { return API::run(1); }

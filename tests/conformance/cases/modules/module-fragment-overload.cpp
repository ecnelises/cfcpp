/* cf-test
purpose = "Include the global overload only while its header is visible."
clauses = ["module.reach", "basic.lookup.qual", "over.match.best"]
units = ["units/module_fragment_overload.cppm"]
mode = "run"
result = 42
*/
import module_fragment_overload;
int main() { return api::sum() + api::choose(0); }

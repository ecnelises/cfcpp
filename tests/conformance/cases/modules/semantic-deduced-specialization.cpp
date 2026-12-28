/* cf-test
purpose = "Select an imported explicit class specialization by deduced type and value."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_specialization.cppm"]
mode = "run"
result = 42
*/
import semantic_deduced_specialization;
int main() { Tag<42> a{40}; Tag<42u> b{2}; return a.answer + b.x; }

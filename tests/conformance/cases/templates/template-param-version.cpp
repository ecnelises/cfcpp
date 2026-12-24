/* cf-test
purpose = "Report support for the extended template parameter kinds."
clauses = ["temp.arg.template", "cpp.predefined"]
mode = "run"
result = 42
years = [26]
*/
static_assert(__cpp_template_parameters == 202502L);
int main() { return 42; }

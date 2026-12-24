/* cf-test
purpose = "Advertise name-independent declarations in C++26."
clauses = ["basic.scope.scope", "cpp.predefined"]
mode = "run"
result = 42
years = [26]
*/
static_assert(__cpp_placeholder_variables == 202306L);
int main() { return 42; }

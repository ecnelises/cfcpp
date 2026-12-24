/* cf-test
purpose = "Provide the feature-test macro for friend lists and expansions."
clauses = ["class.friend", "cpp.predefined"]
mode = "run"
result = 42
years = [26]
*/
static_assert(__cpp_variadic_friend == 202403L);
int main() { return 42; }

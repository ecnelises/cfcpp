/* cf-test
purpose = "Retain ordinary identifiers and hide contract feature macros before C++26."
clauses = ["lex.key", "cpp.predefined", "version.syn"]
mode = "run"
result = 42
years = [20, 23]
*/
#include <version>
#if defined(__cpp_contracts) || defined(__cpp_lib_contracts) ||                \
    defined(__cpp_lib_replaceable_contract_violation_handler)
#error premature contracts
#endif
int pre(int i) { return i; }
int post(int i) { return i; }
int contract_assert(int i) { return i; }
int main() { return contract_assert(post(pre(42))); }

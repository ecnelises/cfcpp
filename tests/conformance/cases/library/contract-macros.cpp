/* cf-test
purpose = "Advertise contract assertions and a replaceable violation handler."
clauses = ["cpp.predefined", "version.syn", "contracts.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
#if __cpp_contracts != 202502L || __cpp_lib_contracts != 202502L
#error contract revision
#endif
#if __cpp_lib_replaceable_contract_violation_handler != 202603L
#error handler revision
#endif
#include <contracts>
int main() { return 42; }

/* cf-test
purpose = "Expose the counting scope feature in the execution and version headers"
clauses = ["execution.syn", "version.syn", "exec.counting.scopes"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
static_assert(__cpp_lib_counting_scope == 202506L);
#include <execution>
static_assert(__cpp_lib_counting_scope == 202506L);
int main() { return 42; }

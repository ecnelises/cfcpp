/* cf-test
purpose = "Expose the parallel scheduler feature through both headers"
clauses = ["execution.syn", "version.syn", "exec.par.scheduler"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
static_assert(__cpp_lib_parallel_scheduler == 202506L);
#include <execution>
static_assert(__cpp_lib_parallel_scheduler == 202506L);
int main() { return 42; }

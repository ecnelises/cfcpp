/* cf-test
purpose = "Publish the adoption dates for both safe reclamation interfaces."
clauses = ["hazard.pointer.syn", "rcu.syn", "version.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
static_assert(__cpp_lib_hazard_pointer == 202306L);
static_assert(__cpp_lib_rcu == 202306L);
#include <hazard_pointer>
#include <rcu>
static_assert(__cpp_lib_hazard_pointer == 202306L);
static_assert(__cpp_lib_rcu == 202306L);
int main() { return 42; }

/* cf-test
purpose = "Check the sender and task feature macros through both headers"
clauses = ["version.syn", "execution.syn", "task.class"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
static_assert(__cpp_lib_senders == 202506L && __cpp_lib_task == 202506L);
#include <execution>
static_assert(__cpp_lib_senders == 202506L && __cpp_lib_task == 202506L);
int main() { return 42; }

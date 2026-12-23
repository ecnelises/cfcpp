/* cf-test
purpose = "Thread identifiers accept fill, alignment and width only."
clauses = ["thread.thread.id", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>
#include <thread>
int main() { std::format("{:x}", std::this_thread::get_id()); } // cf-fail

/* cf-test
purpose = "The count is positive during unwinding and decreases before entering a handler."
clauses = ["uncaught.exceptions","except.ctor"]
mode = "run"
result = 42
*/
#include <exception>
int count;
struct Guard { ~Guard() { count = std::uncaught_exceptions(); } };
int main() {
    try { Guard g; throw 1; }
    catch (...) { return count == 1 && std::uncaught_exceptions() == 0 ? 42 : 1; }
}

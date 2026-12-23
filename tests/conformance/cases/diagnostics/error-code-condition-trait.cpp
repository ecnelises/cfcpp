/* cf-test
purpose = "Reject an enum without the condition conversion trait."
clauses = ["syserr.errcondition.constructors"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <system_error>
#include <string>
enum class E { x };
int main() { std::error_condition e = E::x; } // cf-fail

/* cf-test
purpose = "An errc cannot implicitly initialize an error code."
clauses = ["syserr.errcode.constructors"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <system_error>
#include <string>
int main() { std::error_code e = std::errc::bad_address; } // cf-fail

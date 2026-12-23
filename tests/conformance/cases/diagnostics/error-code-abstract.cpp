/* cf-test
purpose = "An error category is an abstract base class."
clauses = ["syserr.errcat.overview"]
mode = "diagnose"
code = "E.class.abstract"
*/
#include <system_error>
#include <string>
std::error_category cat; // cf-fail

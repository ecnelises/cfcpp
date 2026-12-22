/* cf-test
purpose = "A temporary owner could dangle the returned reference."
clauses = ["propagation"]
mode = "diagnose"
code = "E.overload.deleted"
years = [26]
*/
#include <exception>
int main() {
  auto c = std::exception_ptr_cast<int>(std::make_exception_ptr(42)); // cf-fail
}

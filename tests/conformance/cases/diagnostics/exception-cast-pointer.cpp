/* cf-test
purpose = "Pointer matches may require a conversion that would introduce a temporary."
clauses = ["propagation"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <exception>
int main() {
  auto p = std::make_exception_ptr(42);
  auto c = std::exception_ptr_cast<int *>(p); // cf-fail
}

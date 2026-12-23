/* cf-test
purpose = "Diagnose an attempt to explicitly start a scalar with the aggregate API."
clauses = ["obj.lifetime"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
#include <type_traits>
int main() {
  int x;
  std::start_lifetime(x); // cf-fail
}

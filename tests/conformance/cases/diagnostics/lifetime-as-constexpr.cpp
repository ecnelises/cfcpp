/* cf-test
purpose = "Disallow start_lifetime_as in constant evaluation."
clauses = ["obj.lifetime"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
constexpr int f(bool run) {
  int x = 42;
  return run ? *std::start_lifetime_as<int>(&x) : 0; // cf-fail
}
static_assert(f(true) == 42); // cf-call

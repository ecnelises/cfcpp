/* cf-test
purpose = "Reject an aggregate that is not an implicit-lifetime type."
clauses = ["obj.lifetime"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
#include <type_traits>
struct T {
  int x;
  ~T() {}
};
int main() {
  T t{42};
  std::start_lifetime(t); // cf-fail
}

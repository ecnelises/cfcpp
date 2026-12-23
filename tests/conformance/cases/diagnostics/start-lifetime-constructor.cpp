/* cf-test
purpose = "Reject an implicit-lifetime class with a user-provided constructor."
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
  T(int) {}
  int x;
};
int main() {
  T t(0);
  std::start_lifetime(t); // cf-fail
}

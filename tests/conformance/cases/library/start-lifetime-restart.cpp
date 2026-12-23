/* cf-test
purpose = "Reconstruct fields after restarting a destroyed automatic aggregate."
clauses = ["obj.lifetime","basic.memobj"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
#include <type_traits>
struct X {
  int i, j;
};
int main() {
  X a{40, 2};
  std::destroy_at(&a);
  std::start_lifetime(a);
  std::construct_at(&a.i, 40);
  std::construct_at(&a.j, 2);
  return a.i + a.j;
}

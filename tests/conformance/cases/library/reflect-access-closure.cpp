/* cf-test
purpose = "Reject a closure when querying inaccessible subobjects"
clauses = ["meta.reflection.access.context", "meta.reflection.access.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
using Lambda = decltype([] {});
consteval bool test() {
  try {
    has_inaccessible_subobjects(^^Lambda, access_context::unchecked());
  } catch (const exception &) {
    return true;
  }
  return false;
}
static_assert(test());
int main() { return 42; }

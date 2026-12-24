/* cf-test
purpose = "Reject a pointer into query text even after promotion of the same bytes"
clauses = ["meta.reflection.exception", "meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {};
consteval bool check() {
  auto ok = std::define_static_string(identifier_of(^^S));
  if (extract<const char *>(reflect_constant(ok)) != ok)
    return false;
  try {
    reflect_constant(identifier_of(^^S).data());
  } catch (const exception &) {
    return true;
  }
  return false;
}
static_assert(check());
int main() { return 42; }

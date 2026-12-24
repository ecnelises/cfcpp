/* cf-test
purpose = "Annotate an enumeration and its enumerators independently"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
enum class[[=42]] E { v[[=20]], w[[=22]] };
static_assert(annotations_of(^^E).size() == 1);
int main() {
  return extract<int>(annotations_of(^^E::v)[0]) +
         extract<int>(annotations_of(^^E::w)[0]);
}

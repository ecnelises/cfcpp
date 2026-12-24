/* cf-test
purpose = "Observe an annotation on a block variable"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
int main() {
  [[=42]] int n = 0;
  return extract<int>(annotations_of(^^n)[0]) + n;
}

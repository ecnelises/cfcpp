/* cf-test
purpose = "Nested designators use the target array stride and the selected record layout."
clauses = ["support.types.layout"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
struct C {
  int a[4];
};
struct R {
  int prefix;
  C items[3];
};
int main() { return offsetof(R, items[2].a[1]) + 2; }

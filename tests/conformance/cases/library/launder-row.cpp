/* cf-test
purpose = "A row pointer already makes both rows reachable."
clauses = ["ptr.launder", "basic.compound", "conv.array"]
mode = "run"
result = 42
*/
#include <new>
int main() {
  int a[2][2]{{1,40},{2,42}};
  auto row = std::launder(&a[0]);
  return row[1][1];
}

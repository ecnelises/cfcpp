/* cf-test
purpose = "An element can reach every byte of its only enclosing row."
clauses = ["ptr.launder", "basic.compound", "conv.array"]
mode = "run"
result = 42
*/
#include <new>
int main() {
  int a[1][2]{{40, 2}};
  auto row = std::launder(reinterpret_cast<int (*)[2]>(a[0]));
  return (*row)[0] + (*row)[1];
}

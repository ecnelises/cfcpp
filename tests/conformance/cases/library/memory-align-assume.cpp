/* cf-test
purpose = "Return the same aligned pointer at runtime."
clauses = ["ptr.align"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  alignas(16) int x = 42;
  return *std::assume_aligned<16>(&x);
}

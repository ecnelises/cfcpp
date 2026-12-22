/* cf-test
purpose = "A converting unexpected assignment followed by a scalar assignment switches active members twice."
clauses = ["expected.object.assign","expected.object.obs","expected.un.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, long> x;
  x = std::unexpected(10);
  int y = x.error();
  x = 32;
  return *x + y;
}

/* cf-test
purpose = "Swapping a void success with a failure transfers its error and leaves a dereferenceable success."
clauses = ["expected.void.swap","expected.void.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, int> a, b(std::unexpect, 42);
  a.swap(b);
  *b;
  return a.error();
}

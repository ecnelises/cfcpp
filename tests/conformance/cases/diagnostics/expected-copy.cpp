/* cf-test
purpose = "The copy constructor is unavailable even for a successful result if the error type cannot be copied."
clauses = ["expected.object.cons"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23,26]
*/
#include <expected>
#include <memory>
int main() {
  std::expected<int, std::unique_ptr<int>> a(1);
  auto b = a; // cf-fail
}

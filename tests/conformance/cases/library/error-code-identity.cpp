/* cf-test
purpose = "Categories with equal names and distinct addresses are different."
clauses = ["syserr.errcat.nonvirtuals","syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
struct Local : std::error_category {
  const char *name() const noexcept override { return "local"; }
  std::string message(int) const override { return std::string("error"); }
};
int main() {
  Local x, y;
  std::error_code a(1, x), b(1, y);
  return a != b && x != y && a != std::error_condition(1, y) &&
                 (a < b) != (b < a)
             ? 42
             : 1;
}

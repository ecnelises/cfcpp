/* cf-test
purpose = "A custom category inherits identity mapping and the two default equivalence operations."
clauses = ["syserr.errcat.virtuals","syserr.errcat.derived"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
struct Local : std::error_category {
  const char *name() const noexcept override { return "local"; }
  std::string message(int n) const override {
    return std::string("code ") + std::to_string(n);
  }
};
int main() {
  Local cat;
  std::error_code ec(42, cat);
  std::error_condition c(42, cat);
  return ec == c && c == ec && ec.message() == "code 42" &&
                 ec.default_error_condition() == c
             ? 42
             : 1;
}

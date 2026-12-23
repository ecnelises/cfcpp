/* cf-test
purpose = "The condition category may establish equivalence after the code category rejects it."
clauses = ["syserr.errcat.derived","syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
struct Local : std::error_category {
  const char *name() const noexcept override { return "demo"; }
  std::string message(int) const override { return std::string("right"); }
  bool equivalent(const std::error_code &e, int v) const noexcept override {
    return v == 42 && e.category() == std::generic_category() && e.value() == 7;
  }
};
int main() {
  Local t;
  std::error_condition c(42, t);
  std::error_code e(7, std::generic_category());
  return c == e && e == c ? 42 : 1;
}

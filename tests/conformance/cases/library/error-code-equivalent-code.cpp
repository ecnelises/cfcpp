/* cf-test
purpose = "Dispatch default_error_condition virtually during comparison."
clauses = ["syserr.errcat.derived","syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
struct Local : std::error_category {
  const char *name() const noexcept override { return "demo"; }
  std::string message(int) const override { return std::string("left"); }
  std::error_condition default_error_condition(int v) const noexcept override {
    if (v == 42)
      return std::errc::timed_out;
    return std::error_condition(v, *this);
  }
};
int main() {
  Local t;
  std::error_code e(42, t);
  return e == std::errc::timed_out && e != std::errc::permission_denied ? 42
                                                                        : 1;
}

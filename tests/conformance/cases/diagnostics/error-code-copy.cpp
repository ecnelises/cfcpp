/* cf-test
purpose = "An error category cannot be copied through a derived class."
clauses = ["syserr.errcat.overview"]
mode = "diagnose"
code = "E.copy.deleted"
*/
#include <system_error>
#include <string>
struct C : std::error_category {
  const char *name() const noexcept override { return "cat"; }
  std::string message(int) const override { return "cat"; }
};
int main() {
  C a;
  C b(a); // cf-fail
}

/* cf-test
purpose = "Prefer a user-defined move operation found by argument dependent lookup"
clauses = ["iterator.cust.move"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
namespace user {
struct I {
  int *p;
  int &operator*() const noexcept { return *p; }
};
int iter_move(I i) noexcept { return *i.p; }
} // namespace user
static_assert(std::same_as<std::iter_rvalue_reference_t<user::I>, int>);
int main() {
  int i = 42;
  return std::ranges::iter_move(user::I{&i});
}

/* cf-test
purpose = "Moving a result transfers ownership of the active payload and preserves the source discriminator."
clauses = ["expected.object.cons","unique.ptr.single.ctor"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
#include <memory>
using R = std::expected<std::unique_ptr<int>, std::unique_ptr<int>>;
static_assert(!std::is_copy_constructible_v<R>);
static_assert(std::is_move_constructible_v<R>);
int main() {
  R a = std::make_unique<int>(21),
    b = std::unexpected(std::make_unique<int>(21));
  auto c = std::move(a);
  auto d = std::move(b);
  if (!a || b || *a || b.error())
    return 1;
  return **c + *d.error();
}

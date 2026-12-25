/* cf-test
purpose = "Compose two partially applied adaptors and reuse the closure on different arrays."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto discard = std::views::drop_while([](int n) { return n < 20; });
  auto keep = std::views::take_while([](int n) { return n < 30; });
  const auto pipe = discard | keep;
  int a[]{1, 20, 30, 20}, b[]{10, 11, 22, 40};
  int sum = 0;
  for (int n : a | pipe) sum += n;
  for (int n : b | pipe) sum += n;
  return sum;
}

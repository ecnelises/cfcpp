/* cf-test
purpose = "Neither sentinel comparison nor prefix skipping dereferences a past-the-end iterator."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int calls = 0;
struct Test { bool operator()(int) const { ++calls; return true; } };
int main() {
  auto input = std::views::empty<int>;
  auto a = std::views::take_while(input, Test{});
  auto b = std::views::drop_while(input, Test{});
  return a.begin() == a.end() && b.begin() == b.end() && !calls ? 42 : 1;
}

/* cf-test
purpose = "Apply multiple arrivals to the current phase and publish a completion callback with move-only state."
clauses = ["thread.barrier.class"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
#include <memory>
#include <utility>
struct Action {
  std::unique_ptr<int> value;
  int *result;
  void operator()() noexcept { *result += *value; }
};
int main() {
  int result = 0;
  std::barrier b(4, Action{std::make_unique<int>(21), &result});
  auto one = b.arrive(3);
  auto two = b.arrive();
  one = std::move(two);
  b.wait(std::move(one));
  auto three = b.arrive(4);
  b.wait(std::move(three));
  return result;
}

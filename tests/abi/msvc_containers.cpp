#include <algorithm>
#include <atomic>
#include <memory>
#include <ranges>
#include <vector>

constexpr auto empty = std::views::empty<int>;
static_assert(empty.begin() == empty.end() && empty.size() == 0);

int main() {
  std::vector<int> values{19, 12, 11};
  if (values.size() != 3 ||
      std::find(values.begin(), values.end(), 12) == values.end())
    return 1;
  values.reserve(8);
  auto last = std::make_unique<int>(values.back());
  auto owner = std::make_shared<int>(values.front());
  std::weak_ptr<int> observer = owner;
  auto second = observer.lock();
  if (!second || second.use_count() != 2)
    return 2;
  owner.reset();
  std::atomic<int> value{*second};
  if (value.fetch_add(values[1]) != 19)
    return 3;
  int expected = 31;
  if (!value.compare_exchange_strong(expected, expected + *last))
    return 4;
  int sum = 0;
  for (auto i : std::views::iota(9, 13))
    sum += i;
  return sum == value.load() ? sum : 5;
}

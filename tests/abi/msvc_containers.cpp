#include <algorithm>
#include <atomic>
#include <memory>
#include <ranges>
#include <vector>

constexpr auto empty = std::views::empty<int>;
static_assert(empty.begin() == empty.end() && empty.size() == 0);

struct Padded {
  unsigned char tag;
  int value;
};
static_assert(sizeof(Padded) == 8);

void fill_padding(Padded &a, unsigned char byte) {
  auto p = reinterpret_cast<unsigned char *>(&a);
  p[1] = p[2] = p[3] = byte;
}

bool padded_exchange() {
  Padded initial{2, 19};
  fill_padding(initial, 0x55);
  Padded before = initial;
  fill_padding(before, 0xaa);
  Padded next{4, 23};
  std::atomic<Padded> cell{initial};
  if (!cell.compare_exchange_strong(before, next))
    return false;
  auto read = cell.load();
  if (read.tag != 4 || read.value != 23)
    return false;
  return !cell.compare_exchange_strong(before, initial) && before.tag == 4 &&
         before.value == 23;
}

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
  if (!padded_exchange())
    return 6;
  int sum = 0;
  for (auto i : std::views::iota(9, 13))
    sum += i;
  return sum == value.load() ? sum : 5;
}

#include <algorithm>
#include <new>
int allocations;
void *operator new(std::size_t) {
  ++allocations;
  throw std::bad_alloc{};
}
struct Record {
  int key;
  int index;
};
bool sorted(Record *first, Record *last) {
  if (first == last)
    return true;
  for (auto p = first + 1; p != last; ++p)
    if (p[-1].key > p->key || (p[-1].key == p->key && p[-1].index >= p->index))
      return false;
  return true;
}
int main() {
  int values[] = {1, 40, 3, 2, 5, 4};
  int calls = 0;
  auto tail = std::ranges::stable_partition(values, [&](int i) {
    ++calls;
    return !(i % 2);
  });
  if (allocations != 1 || calls != 6 || tail.begin() != values + 3 ||
      tail.end() != values + 6)
    return 1;
  int ordered[] = {40, 2, 4, 1, 3, 5};
  if (!std::ranges::equal(values, ordered))
    return 2;
  Record entries[] = {{3, 0}, {2, 1}, {1, 2}, {3, 3}, {1, 4}, {2, 5}, {0, 6}};
  std::ranges::stable_sort(entries, {}, &Record::key);
  if (allocations != 2 || !sorted(entries, entries + 7))
    return 3;
  Record halves[] = {{1, 0}, {2, 1}, {2, 2}, {3, 3},
                     {5, 4}, {0, 5}, {2, 6}, {4, 7}};
  std::ranges::inplace_merge(halves, halves + 5, {}, &Record::key);
  if (allocations != 3 || !sorted(halves, halves + 8))
    return 4;
  return 42;
}

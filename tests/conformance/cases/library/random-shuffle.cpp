/* cf-test
purpose = "Verify the swap count, permutation and returned end of a shuffle."
clauses = ["alg.random.shuffle"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <random>
int swaps = 0;
struct Item {
  int key;
};
void swap(Item &a, Item &b) {
  int temp = a.key;
  a.key = b.key;
  b.key = temp;
  ++swaps;
}
int main() {
  std::minstd_rand gen;
  Item data[]{{1}, {2}, {4}, {8}, {16}};
  std::shuffle(data, data + 5, gen);
  if (swaps != 4)
    return 1;
  if (std::ranges::shuffle(data, gen) != data + 5 || swaps != 8)
    return 2;
  int mask = 0;
  for (auto item : data)
    mask |= item.key;
  return mask == 31 ? 42 : 3;
}

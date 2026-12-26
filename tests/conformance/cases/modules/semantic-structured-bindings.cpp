/* cf-test
purpose = "Support structured bindings in semantic template bodies"
clauses = ["module.interface", "dcl.struct.bind"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_structured_bindings.cppm"]
*/
#include <array>
#include <utility>
import semantic_structured_bindings;

constexpr int test_all() {
  Pair p{3, 7};
  swap_fields(p);
  int arr[2] = {10, 20};
  Box<int> b{4, 5};
  b.add_to(2);
  std::pair<int, int> sp{11, 13};
  std::array<int, 2> sa{6, 8};
  Pair list[2] = {{1, 2}, {3, 4}};
  bump_pairs(list);
  std::array<std::pair<int, int>, 2> plist{{{5, 6}, {7, 8}}};
  return sum_pair(p) + (p.a == 7 ? 1 : 0) + sum_array(arr) + b.sum() +
         sum_pair(sp) + sum_pair(sa) + sum_pairs(list) + sum_pairs(plist);
}

static_assert(test_all() == 10 + 1 + 30 + 13 + 24 + 14 + 16 + 26);

int main() {
  Pair p{3, 7};
  swap_fields(p);
  int arr[2] = {10, 20};
  Box<int> b{4, 5};
  b.add_to(2);
  std::pair<int, int> sp{11, 13};
  std::array<int, 2> sa{6, 8};
  Pair list[2] = {{1, 2}, {3, 4}};
  bump_pairs(list);
  std::array<std::pair<int, int>, 2> plist{{{5, 6}, {7, 8}}};
  int res = sum_pair(p) + (p.a == 7 ? 1 : 0) + sum_array(arr) + b.sum() +
            sum_pair(sp) + sum_pair(sa) + sum_pairs(list) + sum_pairs(plist);
  return res == 134 ? 0 : 1;
}

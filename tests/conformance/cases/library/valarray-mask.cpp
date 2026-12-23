/* cf-test
purpose = "Assign through a boolean mask and permute offsets for indirect compound assignment."
clauses = ["mask.array.fill", "mask.array.assign", "indirect.array.fill", "indirect.array.comp.assign", "valarray.access"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
#include <valarray>
using namespace std;
int main() {
  valarray<int> a{1, 2, 3, 4, 5};
  valarray<bool> mask = a % 2 == 0;
  static_assert(is_same_v<decltype(mask[0]), bool &>);
  if (&mask[4] != &mask[0] + 4)
    return 1;
  a[mask] = 10;
  a[mask] = valarray<int>{2, 4};
  valarray<size_t> perm{4, 1, 0};
  a[perm] = 6;
  a[perm] += valarray<int>{10, 5, 2};
  if (a[4] != 16 || a[0] != 8 || a[1] != 11)
    return 2;
  valarray<int> b(3);
  b = a[perm];
  return b.sum() + 7;
}

/* cf-test
purpose = "Deduce the allocator after a bucket count and iterators."
clauses = ["unord.set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
#include <memory>
int main() {
  int a[] = {20, 22};
  std::unordered_set s(a, a + 2, 9, std::allocator<int>{});
  return s.bucket_count() >= 9 ? *s.find(20) + *s.find(22) : 1;
}

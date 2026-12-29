/* cf-test
purpose = "Common iterator conversions preserve both alternatives over counted iterators with differing cv qualification."
clauses = ["temp.friend", "common.iter.const", "counted.iter.const"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int values[]{14, 28};
  using A = std::counted_iterator<int *>;
  using B = std::counted_iterator<const int *>;
  using I = std::common_iterator<A, std::default_sentinel_t>;
  using J = std::common_iterator<B, std::default_sentinel_t>;
  I first(A(values, 2)), last(std::default_sentinel);
  J iter(first), end(last);
  int sum = 0;
  for (; iter != end; ++iter)
    sum += *iter;
  return sum;
}

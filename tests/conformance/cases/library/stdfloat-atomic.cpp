/* cf-test
purpose = "Use the extended representation for atomic arithmetic, comparison and zero hashing."
clauses = ["stdfloat.syn", "atomics.types.float", "unord.hash"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <atomic>
#include <functional>
#include <stdfloat>
template <class T> bool test() {
  std::atomic<T> x{T(-0.0)};
  T expected = T(0);
  if (x.compare_exchange_strong(expected, T(7)))
    return false;
  if (!x.compare_exchange_strong(expected, T(4)))
    return false;
  if (x.fetch_add(T(0.5)) != T(4) || x.load() != T(4.5))
    return false;
  std::hash<T> hash;
  return hash(T(0)) == hash(T(-0.0));
}
int main() { return test<std::float32_t>() && test<std::float64_t>() ? 42 : 1; }

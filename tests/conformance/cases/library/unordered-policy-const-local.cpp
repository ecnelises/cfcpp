/* cf-test
purpose = "Iterate every const bucket and check its reported size and index."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_map<int, int> m{{1, 20}, {2, 22}};
  const auto &c = m;
  int v = 0;
  for (unsigned n = 0; n < c.bucket_count(); ++n) {
    std::size_t cnt = 0;
    for (auto it = c.cbegin(n); it != c.cend(n); ++it) {
      ++cnt;
      if (c.bucket(it->first) != n)
        return 1;
      v += it->second;
    }
    if (cnt != c.bucket_size(n))
      return 2;
  }
  return v;
}

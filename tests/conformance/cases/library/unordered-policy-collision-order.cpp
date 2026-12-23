/* cf-test
purpose = "Rehash colliding equivalent groups without permuting any one group."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
struct H {
  std::size_t operator()(int) const noexcept { return 0; }
};
int main() {
  std::unordered_multimap<int, int, H> m;
  for (int i = 0; i < 42; ++i)
    m.emplace(i % 3, i);
  int before[14], n = 0;
  auto a = m.equal_range(1);
  for (auto i = a.first; i != a.second; ++i)
    before[n++] = i->second;
  m.rehash(127);
  auto r = m.equal_range(1);
  int j = 0;
  for (auto i = r.first; i != r.second; ++i)
    if (before[j++] != i->second)
      return 1;
  return n == 14 && j == 14 && m.bucket_size(m.bucket(1)) == 42 ? 42 : 2;
}

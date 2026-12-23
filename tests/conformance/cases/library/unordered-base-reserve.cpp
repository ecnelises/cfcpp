/* cf-test
purpose = "Honor a reduced maximum load factor when reserving element capacity."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s;
  s.max_load_factor(0.5f);
  s.reserve(21);
  return s.bucket_count() >= 42 ? 42 : 1;
}

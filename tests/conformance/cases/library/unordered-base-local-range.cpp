/* cf-test
purpose = "Visit all elements exactly once through the bucket interface."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s{20, 22};
  int n = 0;
  for (unsigned i = 0; i < s.bucket_count(); ++i)
    for (auto j = s.begin(i); j != s.end(i); ++j)
      n += *j;
  return n;
}

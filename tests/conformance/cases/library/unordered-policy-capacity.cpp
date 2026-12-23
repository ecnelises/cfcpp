/* cf-test
purpose = "Report size limits and the initial load policy."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
int main() {
  std::unordered_set<int> s;
  return s.empty() && s.max_size() >= 42 && s.max_bucket_count() >= 4 &&
                 s.max_load_factor() == 1
             ? 42
             : 1;
}

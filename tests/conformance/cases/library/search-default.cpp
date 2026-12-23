/* cf-test
purpose = "Return both ends of the first matching range"
clauses = ["func.search.default"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  const char text[] = "ababcab", pattern[] = "abc";
  std::default_searcher s(pattern, pattern + 3);
  auto x = s(text, text + 7);
  return x.first == text + 2 && x.second == text + 5 ? 42 : 0;
}

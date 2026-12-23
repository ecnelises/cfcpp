/* cf-test
purpose = "Retain overlapping candidate windows after a mismatched prefix"
clauses = ["func.search.bm"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  const char text[] = "ababcab", pattern[] = "abc";
  std::boyer_moore_searcher s(pattern, pattern + 3);
  auto x = s(text, text + 7);
  return x.first == text + 2 && x.second == text + 5 ? 42 : 0;
}

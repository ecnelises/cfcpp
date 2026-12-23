/* cf-test
purpose = "Use a preprocessed pattern with the searcher overload"
clauses = ["func.search.bmh","alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <functional>
int main() {
  const char text[] = "ababcab", pattern[] = "abc";
  std::boyer_moore_horspool_searcher s(pattern, pattern + 3);
  return std::search(text, text + 7, s) == text + 2 ? 42 : 0;
}

/* cf-test
purpose = "Find the first complete subsequence after a matching prefix"
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
int main() {
  const char text[] = "ababcab", pattern[] = "abc";
  return std::search(text, text + 7, pattern, pattern + 3) == text + 2 ? 42 : 0;
}

/* cf-test
purpose = "Distinguish default and failed results, compare prefixes, and move with a selected allocator."
clauses = ["re.results.const", "re.results.size", "re.results.swap", "re.results.nonmember"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  cmatch m, n;
  if (!(m == n) || m.ready() || !m.empty() || !m.max_size())
    return 1;
  regex r("(ab)(c)?");
  if (regex_search("x", m, r) || !m.ready() || m == n)
    return 2;
  if (regex_search("y", n, r) || m != n)
    return 3;
  if (!regex_search("ab!", m, r) || m == n)
    return 4;
  cmatch copy(m, m.get_allocator()), next(std::move(copy), n.get_allocator());
  if (m != next || next.position(2) != 3 || next[2].matched ||
      next.end() - next.begin() != 3)
    return 5;
  swap(next, n);
  if (m != n || !next.empty() || !next.ready())
    return 6;
  if (!regex_search("-ab!", n, r) || m == n)
    return 7;
  return 42;
}

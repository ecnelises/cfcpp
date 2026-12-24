/* cf-test
purpose = "Normalize unregistered names for equality and hashing but keep different encodings distinct."
clauses = ["text.encoding.members", "text.encoding.cmp", "text.encoding.hash"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <text_encoding>
#include <unordered_set>
using E = std::text_encoding;
constexpr E a("X-800-0"), b("x08000"), c("X-8");
static_assert(a.mib() == E::other && b.mib() == E::other);
static_assert(a == b && c != a && a == E::other);
static_assert(E{} == E::unknown && E() != E(""));
static_assert(E("shift_jis") != E("Windows-31j"));
int main() {
  std::unordered_set<E> s;
  s.insert(a);
  s.insert(b);
  s.insert(c);
  s.insert(E("utf8"));
  s.insert(E::UTF8);
  return s.size() == 3 && s.contains(E("X---008")) ? 42 : 1;
}

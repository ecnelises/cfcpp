/* cf-test
purpose = "Resolve two injected class names as their common primary template."
clauses = ["temp.local", "class.member.lookup"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T> struct Base {
  T n;
};
struct Both : Base<int>, Base<short> {};
using P = Both::Base<char>;
static_assert(std::is_same_v<P, Base<char>>);
int main() {
  P p{42};
  return p.n;
}

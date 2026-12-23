/* cf-test
purpose = "Preserve both cursors and the data pointer across a move."
clauses = ["spanstream.cons","spanbuf.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <spanstream>
#include <string_view>
#include <utility>
#include <limits>
#include <type_traits>
int main() {
  char text[] = "abc";
  std::spanstream a(text);
  a.get();
  a << '!';
  std::spanstream b(std::move(a));
  return b.get() == 'b' && b.span().data() == text && b.span().size() == 1 ? 42
                                                                           : 1;
}

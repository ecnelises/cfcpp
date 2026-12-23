/* cf-test
purpose = "Keep both sequences in caller-owned storage."
clauses = ["spanbuf.cons"]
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
  char data[2]{};
  std::spanbuf s(data);
  s.sputn("42", 2);
  return s.span().size() == 2 && s.sbumpc() == '4' && s.sbumpc() == '2' ? 42
                                                                        : 1;
}

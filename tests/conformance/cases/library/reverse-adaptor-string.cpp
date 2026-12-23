/* cf-test
purpose = "Share a reversed character sequence between a string and a string view"
clauses = ["string.iterators","string.view.iterators"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <string>
#include <string_view>
int main() {
  std::string s("abc");
  *s.rbegin() = '*';
  std::string_view v(s.data(), s.size());
  return *v.crbegin() == *s.rbegin() && v.rend() - v.crbegin() == 3 &&
                 s.rend() - s.crbegin() == 3 && *std::rbegin(v) == '*'
             ? 42
             : 0;
}

/* cf-test
purpose = "Accept an object implicitly convertible to string_view."
clauses = ["istringstream.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
#include <string_view>
struct Text {
  operator std::string_view() const { return std::string_view("42"); }
};
int main() {
  Text v;
  std::istringstream s(v);
  int n = 0;
  s >> n;
  return n;
}

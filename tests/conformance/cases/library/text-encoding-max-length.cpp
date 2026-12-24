/* cf-test
purpose = "Copy the entire maximum length spelling and append a terminator."
clauses = ["text.encoding.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <string_view>
#include <text_encoding>
constexpr bool check() {
  char name[63]{};
  for (auto &c : name)
    c = 'x';
  std::text_encoding e(std::string_view(name, 63));
  name[0] = '!';
  return e == std::text_encoding::other && e.name()[0] == 'x' &&
         e.name()[62] == 'x' && !e.name()[63];
}
static_assert(check());
int main() { return 42; }

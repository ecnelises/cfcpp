/* cf-test
purpose = "A null facet argument preserves the name and identity of a locale."
clauses = ["locale.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct Tag : std::locale::facet {
  inline static std::locale::id id{};
};
int main() {
  std::locale l;
  std::locale b(l, static_cast<Tag *>(nullptr));
  return b == l && !std::has_facet<Tag>(b) ? 42 : 1;
}

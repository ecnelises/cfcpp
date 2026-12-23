/* cf-test
purpose = "Allow a const-qualified facet type with externally managed lifetime."
clauses = ["locale.facet","locale.global.templates"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct Tag : std::locale::facet {
  inline static std::locale::id id{};
  Tag() : std::locale::facet(1) {}
  int n = 42;
};
int main() {
  const Tag t;
  std::locale l(std::locale::classic(), &t);
  return std::use_facet<const Tag>(l).n;
}

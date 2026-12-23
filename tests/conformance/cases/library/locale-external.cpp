/* cf-test
purpose = "Leave a facet constructed with a positive reference count with its owner."
clauses = ["locale.facet"]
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
  Tag t;
  {
    std::locale l(std::locale(), &t);
    if (&std::use_facet<Tag>(l) != &t)
      return 1;
  }
  return t.n;
}

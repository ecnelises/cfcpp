/* cf-test
purpose = "Copy global defaults on construction and restore the previous locale."
clauses = ["locale.statics","locale.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct Tag : std::locale::facet {
  inline static std::locale::id id{};
};
int main() {
  std::locale named("C");
  if (named != std::locale::classic() || named.name() != "C")
    return 1;
  std::locale t(named, new Tag);
  std::locale old = std::locale::global(t);
  if (std::locale() != t || t.name() != "*")
    return 2;
  std::locale::global(old);
  return old == std::locale() ? 42 : 3;
}

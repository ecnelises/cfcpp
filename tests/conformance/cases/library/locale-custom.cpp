/* cf-test
purpose = "Find a user-defined facet by its public static identifier."
clauses = ["locale.facet","locale.global.templates"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct Thing : std::locale::facet {
  inline static std::locale::id id{};
  int n = 42;
};
int main() {
  std::locale a;
  std::locale b(a, new Thing);
  return std::use_facet<Thing>(b).n;
}

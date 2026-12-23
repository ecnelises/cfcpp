/* cf-test
purpose = "Combine one facet from another unnamed locale without losing existing facets."
clauses = ["locale.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct F : std::locale::facet {
  inline static std::locale::id id{};
};
struct G : std::locale::facet {
  inline static std::locale::id id{};
};
int main() {
  std::locale a(std::locale(), new F);
  std::locale b(std::locale(), new G);
  std::locale c = a.combine<G>(b);
  return std::has_facet<F>(c) && std::has_facet<G>(c) &&
                 &std::use_facet<G>(c) == &std::use_facet<G>(b)
             ? 42
             : 1;
}

/* cf-test
purpose = "A missing custom facet is reported by both global templates."
clauses = ["locale.global.templates"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct F : std::locale::facet {
  inline static std::locale::id id{};
};
int main() {
  std::locale loc;
  if (std::has_facet<F>(loc))
    return 1;
  try {
    std::use_facet<F>(loc);
  } catch (const std::bad_cast &) {
    return 42;
  }
  return 2;
}

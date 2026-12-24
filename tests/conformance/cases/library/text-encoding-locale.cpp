/* cf-test
purpose = "Select the encoding from the locale's character classification category."
clauses = ["text.encoding.members", "locale.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <locale>
#include <text_encoding>
int main() {
  using E = std::text_encoding;
  auto u = std::locale("C.UTF-8");
  if (u.encoding() != E::UTF8 || std::locale::classic().encoding() != E::ASCII)
    return 1;
  if (std::locale("").encoding() != E::environment())
    return 2;
  auto mix = std::locale(u, std::locale::classic(), std::locale::ctype);
  return mix.encoding() == E::ASCII ? 42 : 3;
}

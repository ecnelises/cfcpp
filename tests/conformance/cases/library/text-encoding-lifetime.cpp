/* cf-test
purpose = "Iterate an alias view after destroying the text_encoding from which it was acquired."
clauses = ["text.encoding.members", "text.encoding.aliases"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <string_view>
#include <text_encoding>
using E = std::text_encoding;
auto view() {
  E value("iso-8859-1");
  return value.aliases();
}
int main() {
  auto v = view();
  auto last = v.end();
  if (last - v.begin() != static_cast<std::ptrdiff_t>(v.size()))
    return 1;
  if (E(*--last) != E::ISOLatin1 || E(v.back()) != E::ISOLatin1)
    return 2;
  if (std::string_view(v[0]) != "ISO_8859-1:1987")
    return 3;
  auto a = v.begin();
  a += 2;
  return a - 2 == v.begin() && 2 + v.begin() == a ? 42 : 4;
}

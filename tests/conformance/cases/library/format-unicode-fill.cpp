/* cf-test
purpose = "A non-BMP scalar fills narrow and wide fields around whole grapheme clusters."
clauses = ["format.string.std", "format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
  if (std::format("{:🤡^4}", "A") != "🤡A🤡🤡")
    return 1;
  if (std::format("{:界<3}", 1) != "1界界")
    return 2;
  if (std::format("{:5.2}", "👨‍👩‍👦abc") != "👨‍👩‍👦   ")
    return 3;
  if (std::format(L"{:🤡>4}", L"字") != L"🤡🤡字")
    return 4;
  if (std::format(L"{:^4.2}", L"👩🏽‍🚀abc") != L" 👩🏽‍🚀 ")
    return 5;
  return 42;
}

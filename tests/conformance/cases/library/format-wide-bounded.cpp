/* cf-test
purpose = "Wide bounded output advances by the written count and reports full size."
clauses = ["format.functions", "format.arg.store"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
  wchar_t out[8]{};
  auto r = std::format_to_n(out, 3, L"[{}]", 42);
  if (r.out != out + 3 || r.size != 4 || std::wstring_view(out) != L"[42")
    return 1;
  int a = 42;
  auto values = std::make_wformat_args(a);
  return std::vformat(L"{:*>4}", values) == L"**42" ? 42 : 2;
}

#include <string>
#include <string_view>

constexpr bool static_views() {
  using namespace std::literals;
  auto s = "hello"sv;
  auto ws = L"ab\0cd"sv;
  auto u = u8"a\u03c0"sv;
  return s.starts_with("he") && s.find("ll") == 2 && s.compare("hello") == 0 &&
         ws.find(L'c') == 3 && ws.ends_with(L"cd") && u.size() == 3 &&
         u.find(u[1]) == 1;
}
static_assert(static_views());

constexpr bool small() {
  std::string s = "abc";
  s += "def";
  return s.size() == 6 && s[4] == 'e';
}
static_assert(small());

int main() {
  std::string s = "abcdefghij";
  s += s;
  if (s.size() != 20 || s.substr(7, 4) != "hija")
    return 1;
  std::string_view part(s.data() + 4, 10);
  if (!part.starts_with("ef") || part.find("jab") != 5)
    return 2;
  wchar_t text[70]{};
  for (unsigned i = 0; i < 64; ++i)
    text[i] = wchar_t(0x4e00 + i);
  std::wstring_view view(text + 1);
  if (view.size() != 63 || view.find(text[48]) != 47 ||
      view.find(wchar_t(0x4fff)) != std::wstring_view::npos ||
      view.find(text[63]) != 62 || view.compare(text + 1) != 0)
    return 4;
  return static_views() && small() ? 42 : 3;
}

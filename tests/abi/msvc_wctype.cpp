#include <cwctype>
#include <type_traits>
#include <wctype.h>

static_assert(std::is_same_v<std::wctype_t, unsigned short>);
static_assert(std::is_same_v<std::wctrans_t, wchar_t>);

std::wctype_t upper_property();
std::wctrans_t lower_mapping();
int classify(wint_t c, wctype_t property);
wint_t convert(wint_t c, wctrans_t mapping);

#ifdef PROVIDER
std::wctype_t upper_property() { return std::wctype("upper"); }
std::wctrans_t lower_mapping() { return std::wctrans("tolower"); }
int classify(wint_t c, wctype_t property) { return std::iswctype(c, property); }
wint_t convert(wint_t c, wctrans_t mapping) {
  return std::towctrans(c, mapping);
}
#else
int main() {
  auto prop = upper_property();
  if (!iswctype(L'Q', prop) || iswctype(L'q', prop))
    return 1;
  if (towctrans(L'Q', lower_mapping()) != L'q')
    return 2;
  auto digit = wctype("digit");
  if (!classify(L'9', digit) || classify(L'A', digit))
    return 3;
  return convert(L'q', wctrans("toupper")) == L'Q' ? 42 : 4;
}
#endif

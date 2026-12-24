/* cf-test
purpose = "Classify basic wide characters by property and apply named mappings."
clauses = ["cwctype.syn", "cctype.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cctype>
#include <ctype.h>
#include <cwctype>
#include <wctype.h>
int main() {
  const char *names[] = {"alnum", "alpha", "blank", "cntrl", "digit", "graph",
                         "lower", "print", "punct", "space", "upper", "xdigit"};
  int (*narrow[])(int) = {isalnum, isalpha, isblank, iscntrl,
                          isdigit, isgraph, islower, isprint,
                          ispunct, isspace, isupper, isxdigit};
  int (*wide[])(wint_t) = {iswalnum, iswalpha, iswblank, iswcntrl,
                           iswdigit, iswgraph, iswlower, iswprint,
                           iswpunct, iswspace, iswupper, iswxdigit};
  for (int i = 0; i < 12; ++i) {
    auto property = std::wctype(names[i]);
    if (!property)
      return 1;
    for (int c = 0; c < 128; ++c) {
      bool expected = narrow[i](c);
      if (bool(wide[i](c)) != expected ||
          bool(iswctype(c, property)) != expected)
        return 2;
    }
  }
  if (iswalpha(WEOF) || std::towupper(WEOF) != WEOF || wctype("unsupported") ||
      wctrans("upper"))
    return 3;
  if (towctrans(L'J', wctrans("tolower")) != L'j')
    return 4;
  return towctrans(L'x', wctrans("toupper")) == L'X' ? 42 : 5;
}

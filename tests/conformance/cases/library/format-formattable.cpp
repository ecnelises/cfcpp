/* cf-test
purpose = "The formattable concept distinguishes narrow, wide and disabled specializations."
clauses = ["format.formattable", "format.formatter.spec"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
static_assert(std::formattable<int, char>);
static_assert(std::formattable<const char (&)[3], char>);
static_assert(std::formattable<std::wstring, wchar_t>);
static_assert(!std::formattable<int *, char>);
static_assert(!std::formattable<char16_t, char>);
static_assert(!std::formattable<wchar_t, char>);
static_assert(!std::formattable<const char *, wchar_t>);
static_assert(std::formattable<char, wchar_t>);
int main() { return 42; }

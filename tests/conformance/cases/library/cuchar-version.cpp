/* cf-test
purpose = "Report the C23 wide character and Unicode header versions."
clauses = ["cwchar.syn", "cuchar.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cuchar>
#include <cwchar>
static_assert(__STDC_VERSION_WCHAR_H__ == 202311L);
static_assert(__STDC_VERSION_UCHAR_H__ == 202311L);
int main() { return 42; }

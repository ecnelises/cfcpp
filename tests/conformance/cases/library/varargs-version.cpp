/* cf-test
purpose = "Publish the C23 header version through cstdarg"
clauses = ["cstdarg.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <cstdarg>
static_assert(__STDC_VERSION_STDARG_H__ == 202311L);
int main() { return 42; }

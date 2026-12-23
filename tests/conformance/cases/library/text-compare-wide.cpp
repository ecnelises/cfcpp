/* cf-test
purpose = "Compare wide strings and their views including embedded null characters."
clauses = ["string.view.comparison", "string.cmp", "over.match.oper"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::wstring a(L"w\0x", 3);
  std::wstring_view b(L"w\0y", 3);
  return a != b && b != a && a < b && b > a && L"w" < a && L"w" != a &&
                 (a <=> b) < 0 && (b <=> a) > 0 && !(a == b) && b >= a
             ? 42
             : 1;
}

/* cf-test
purpose = "Detect exhausted output capacity without writing past the specified bound."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  wchar_t b[5] = L"abcd";
  if (std::swprintf(b, 0, L"42") >= 0 || b[0] != 'a')
    return 1;
  if (std::swprintf(b, 2, L"%d", 42) >= 0 || b[2] != 'c')
    return 2;
  if (std::swprintf(b, 3, L"%d", 42) != 2 || b[2] || b[3] != 'd')
    return 3;
  if (std::swprintf(b, 3, L"%lc%c", 0, 'A') != 2 || b[0] || b[1] != 'A' || b[2])
    return 4;
  return 42;
}

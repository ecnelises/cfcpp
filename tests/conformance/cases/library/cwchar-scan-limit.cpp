/* cf-test
purpose = "Handle empty input, a mismatching literal, suppression and scansets that include a closing bracket."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  int x = 42;
  if (std::swscanf(L"", L"%d", &x) != EOF || std::swscanf(L"x", L"%d", &x) != 0)
    return 1;
  if (std::swscanf(L"abc", L"x%d", &x) != 0 || x != 42)
    return 2;
  wchar_t b[5]{};
  if (std::swscanf(L"]-aa42", L"%4l[]a-]%2d", b, &x) != 2 ||
      std::wcscmp(b, L"]-aa"))
    return 3;
  int count = -1;
  if (std::swscanf(L" a 42z", L" %*c %d%n", &x, &count) != 1 || count != 5)
    return 4;
  return x;
}

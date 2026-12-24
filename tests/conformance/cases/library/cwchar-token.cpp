/* cf-test
purpose = "Interleave wide tokenization contexts and vary the delimiter set."
clauses = ["cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  wchar_t a[] = L",,one,two;3", b[] = L"x|y";
  wchar_t *p = nullptr, *q = nullptr;
  if (std::wcstok(a, L",", &p) != a + 2 || std::wcstok(b, L"|", &q) != b)
    return 1;
  if (std::wcscmp(std::wcstok(nullptr, L";", &p), L"two"))
    return 2;
  if (*std::wcstok(nullptr, L"|", &q) != L'y' || std::wcstok(nullptr, L"|", &q))
    return 3;
  if (*std::wcstok(nullptr, L";", &p) != L'3' || std::wcstok(nullptr, L";", &p))
    return 4;
  return !std::wcscmp(a + 2, L"one") ? 42 : 5;
}

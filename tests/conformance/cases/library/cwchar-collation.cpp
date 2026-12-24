/* cf-test
purpose = "Transform classic collation keys with exact and insufficient capacities."
clauses = ["cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  wchar_t key[6] = {};
  if (std::wcsxfrm(nullptr, L"five", 0) != 4 ||
      std::wcsxfrm(key, L"five", 2) != 4)
    return 1;
  if (std::wcsxfrm(key, L"five", 5) != 4 || std::wcscmp(key, L"five"))
    return 2;
  return std::wcscoll(key, L"four") < 0 && std::wcscoll(key, key) == 0 ? 42 : 3;
}

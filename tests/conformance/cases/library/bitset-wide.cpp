/* cf-test
purpose = "Translate wide digits and select a different wide output alphabet."
clauses = ["bitset.cons","bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<5> v(L"101");
  return v.to_string<wchar_t>(L'-', L'#') == L"--#-#" ? 42 : 1;
}

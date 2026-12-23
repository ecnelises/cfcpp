/* cf-test
purpose = "Widen, narrow, query and replace the default wide fill character."
clauses = ["basic.ios.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::wios s(nullptr);
  if (s.widen('a') != L'a' || s.narrow(L'@', '?') != '@')
    return 2;
  return s.fill(L'*') == L' ' && s.fill() == L'*' ? 42 : 1;
}

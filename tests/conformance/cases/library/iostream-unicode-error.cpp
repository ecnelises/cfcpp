/* cf-test
purpose = "Write supplementary and BMP code points to the wide diagnostic streams."
clauses = ["wide.stream.objects"]
mode = "run"
result = 42
hosted = true
stderr = "🤝你好"
profile = "wide-utf8"
*/
#include <iostream>
#include <string>
int main() {
  std::wclog << L"🤝";
  std::wcerr << L"你好";
  return std::wclog && std::wcerr ? 42 : 1;
}

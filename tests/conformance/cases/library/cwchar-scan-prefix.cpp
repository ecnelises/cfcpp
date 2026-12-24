/* cf-test
purpose = "Reject a truncated floating exponent and leave the first unrelated character unread."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  auto f = std::tmpfile();
  if (!f || std::fputws(L"1.5e+x42", f) < 0)
    return 1;
  std::rewind(f);
  float number = 12;
  if (std::fwscanf(f, L"%f", &number) != 0 || number != 12 ||
      std::getwc(f) != 'x')
    return 2;
  int n = 0;
  if (std::fwscanf(f, L"%d", &n) != 1 || !std::feof(f))
    return 3;
  return std::fclose(f) ? 4 : n;
}

/* cf-test
purpose = "Leave the first character after a wide stream conversion unread."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
int main() {
  std::setlocale(LC_ALL, "C.UTF-8");
  auto file = std::tmpfile();
  if (!file)
    return 1;
  if (std::fwprintf(file, L"%ls=%+05d \u4e00", L"id", 42) != 10)
    return 2;
  std::rewind(file);
  wchar_t name[8]{};
  int v = 0;
  if (std::fwscanf(file, L"%7l[^=]=%d", name, &v) != 2 ||
      std::wcscmp(name, L"id"))
    return 3;
  if (std::getwc(file) != ' ' || std::getwc(file) != L'\u4e00')
    return 4;
  if (std::fwscanf(file, L"%d", &v) != EOF)
    return 5;
  return std::fclose(file) ? 6 : v;
}

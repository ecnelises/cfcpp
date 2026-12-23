/* cf-test
purpose = "Verify initial ties and unit buffering for standard streams."
clauses = ["narrow.stream.objects","wide.stream.objects"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  return std::cin.tie() == &std::cout && std::cerr.tie() == &std::cout &&
                 std::wcin.tie() == &std::wcout &&
                 std::wcerr.tie() == &std::wcout &&
                 (std::cerr.flags() & std::ios::unitbuf) &&
                 (std::wcerr.flags() & std::wios::unitbuf)
             ? 42
             : 1;
}

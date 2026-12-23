/* cf-test
purpose = "Copy only available characters without appending a terminator."
clauses = ["string.copy","string.substr"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  char s[] = {'1', '2', '3'};
  std::string a(s, 3);
  char d[5]{};
  return a.copy(d, 55, 1) == 2 && d[0] == '2' && d[1] == '3' && !d[2] &&
                 a.substr(1) == "23"
             ? 42
             : 1;
}

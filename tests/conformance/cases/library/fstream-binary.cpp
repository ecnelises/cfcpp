/* cf-test
purpose = "Transfer embedded zero bytes and observe the short final read."
clauses = ["filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  char data[] = {'a', 0, 'b', '*'};
  {
    std::ofstream s("answer", std::ios::binary);
    s.write(data, 4).flush();
  }
  std::ifstream s("answer", std::ios::binary);
  char text[5]{};
  s.read(text, 5);
  return s.fail() && s.eof() && s.gcount() == 4 && text[1] == 0 &&
                 text[2] == 'b'
             ? text[3]
             : 0;
}

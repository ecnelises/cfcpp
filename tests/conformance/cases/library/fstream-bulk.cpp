/* cf-test
purpose = "Keep putback and position checkpoints across direct binary block transfers."
clauses = ["filebuf.virtuals", "streambuf.virt.get", "streambuf.virt.put"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <fstream>
#include <string>
int main() {
  constexpr auto binary = std::ios::binary;
  const char *name = "bulk.data";
  {
    std::fstream file(name,
                      binary | std::ios::in | std::ios::out | std::ios::trunc);
    file.write("0123456789", 10);
    if (!file || file.tellp() != 10)
      return 1;
    file.seekg(0);
    if (file.peek() != '0')
      return 2;
    char data[10]{};
    file.read(data, 6);
    if (file.gcount() != 6 || std::string(data, 6) != "012345")
      return 3;
    file.unget();
    if (!file || file.tellg() != 5)
      return 4;
    file.write("AB", 2);
    if (!file || file.tellp() != 7)
      return 5;
    file.seekg(4);
    file.read(data, 10);
    if (file.gcount() != 6 || std::string(data, 6) != "4AB789" || !file.eof())
      return 6;
    file.clear();
    file.putback('Z');
    if (file.tellg() != 9 || file.peek() != 'Z')
      return 7;
    file.read(data, 4);
    if (file.gcount() != 1 || data[0] != 'Z')
      return 8;
  }
  {
    std::ifstream in(name, binary);
    char data[10];
    in.read(data, 10);
    if (!in || std::string(data, 10) != "01234AB789")
      return 9;
  }
  return std::remove(name) ? 10 : 42;
}

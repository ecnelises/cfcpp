/* cf-test
purpose = "Block operations orient a stream to bytes and closing it releases the orientation."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cwchar>
int main() {
  auto f = std::tmpfile();
  char b[4] = "abc";
  if (!f || std::fwide(f, 0) || std::fwrite(b, 1, 3, f) != 3 ||
      std::fwide(f, 1) >= 0)
    return 1;
  std::rewind(f);
  if (std::fread(b, 1, 3, f) != 3 || b[1] != 'b' || std::fwide(f, 0) >= 0)
    return 2;
  return std::fclose(f) ? 3 : 42;
}

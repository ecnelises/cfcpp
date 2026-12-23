/* cf-test
purpose = "Read embedded zero bytes and distinguish the byte count from EOF."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdin = "a\u0000b\n"
*/
#include <cstdio>
int main() {
  char text[5] = {};
  auto n = std::fread(text, 1, 5, stdin);
  return n == 4 && text[0] == 'a' && text[1] == '\0' && text[2] == 'b' &&
                 text[3] == '\n' && std::feof(stdin)
             ? 42
             : 0;
}

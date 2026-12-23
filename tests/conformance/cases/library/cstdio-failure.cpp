/* cf-test
purpose = "Leave the first mismatching character unread and distinguish EOF from matching failure."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  if (!f)
    return 1;
  if (std::fputs("42z  12", f) < 0)
    return 2;
  std::rewind(f);
  int x = 0, y = 0;
  if (std::fscanf(f, "%d%d", &x, &y) != 1 || x != 42 || y ||
      std::fgetc(f) != 'z')
    return 3;
  if (std::fscanf(f, "%d", &y) != 1 || y != 12 ||
      std::fscanf(f, "%d", &y) != EOF)
    return 4;
  if (std::sscanf("abc", "%d", &y) != 0 || std::sscanf(" ", "%d", &x) != EOF)
    return 5;
  return !std::fclose(f) ? 42 : 6;
}

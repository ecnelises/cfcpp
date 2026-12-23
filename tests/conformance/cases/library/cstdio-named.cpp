/* cf-test
purpose = "Create an exclusive file, append after seeking, rename and remove it."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto f = std::fopen("cf-file.bin", "wbx");
  if (!f)
    return 1;
  if (std::fputc('A', f) != 'A' || std::fclose(f))
    return 2;
  if (std::fopen("cf-file.bin", "wbx"))
    return 3;
  f = std::fopen("cf-file.bin", "ab");
  if (!f)
    return 4;
  if (std::fseek(f, 0, SEEK_SET) || std::putc('B', f) != 'B' || std::fclose(f))
    return 5;
  if (std::rename("cf-file.bin", "cf-renamed.bin"))
    return 6;
  f = std::fopen("cf-renamed.bin", "rb");
  if (!f)
    return 7;
  if (std::getc(f) != 'A' || std::getc(f) != 'B' || std::fclose(f))
    return 8;
  return !std::remove("cf-renamed.bin") && !std::fopen("cf-renamed.bin", "rb")
             ? 42
             : 9;
}

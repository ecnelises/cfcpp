/* cf-test
purpose = "Count complete items on a short read and leave the file alone on zero-sized transfers."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  unsigned char src[6]{1, 255, 3, 0, 4, 5}, out[8]{};
  auto f = std::tmpfile();
  if (!f)
    return 1;
  if (std::fwrite(src, 2, 3, f) != 3 || std::fwrite(src, 0, 5, f))
    return 2;
  std::rewind(f);
  if (std::fread(out, 3, 0, f) || std::ftell(f) != 0L ||
      std::fread(out, 2, 4, f) != 3)
    return 3;
  for (int i = 0; i < 6; ++i)
    if (out[i] != src[i])
      return 4;
  return std::feof(f) && !std::ferror(f) && !std::fclose(f) ? 42 : 5;
}

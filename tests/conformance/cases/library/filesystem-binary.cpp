/* cf-test
purpose = "Copy embedded zero bytes, resize and verify all bytes through a path stream."
clauses = ["fs.op.copy.file", "fs.op.is.empty", "fs.op.file.size", "fs.op.resize.file"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  P p = u"中文-🐱";
  unsigned char data[339];
  for (unsigned i = 0; i < 339; ++i)
    data[i] = static_cast<unsigned char>(i);
  {
    std::ofstream f(p, std::ios::binary);
    for (int i = 0; i < 51; ++i)
      f.write(reinterpret_cast<const char *>(data), 339);
    if (!f)
      return 1;
  }
  if (!fs::copy_file(p, "dest") || fs::file_size("dest") != 17289)
    return 2;
  fs::resize_file(p, 0);
  if (!fs::is_empty(p) || fs::is_empty("dest"))
    return 3;
  {
    std::ifstream f("dest", std::ios::binary);
    unsigned char bytes[339];
    for (int i = 0; i < 51; ++i) {
      f.read(reinterpret_cast<char *>(bytes), 339);
      if (!f)
        return 4;
      for (int j = 0; j < 339; ++j)
        if (bytes[j] != data[j])
          return 5;
    }
    if (f.get() != -1)
      return 6;
  }
  if (!fs::copy_file(p, "dest", fs::copy_options::overwrite_existing) ||
      !fs::is_empty("dest"))
    return 7;
  return fs::remove(p) && fs::remove("dest") ? 42 : 8;
}

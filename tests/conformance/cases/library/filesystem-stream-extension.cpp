/* cf-test
purpose = "Decompose a Windows stream name separately from its host file's extension while treating colons as ordinary POSIX characters."
clauses = ["fs.path.decompose", "fs.path.query", "fs.path.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>

using Path = std::filesystem::path;
int main() {
  Path p(u8"树/entry.tar.gz:preview.txt");
  if (p.filename() != "entry.tar.gz:preview.txt" || !p.has_extension())
    return 1;
#ifdef _WIN32
  if (p.stem() != "entry.tar" || p.extension() != ".gz")
    return 2;
  p.replace_extension("log");
  if (p != Path(u8"树/entry.tar.log"))
    return 3;
  Path hidden("C:dir/.profile:stream.ext");
  if (hidden.stem() != ".profile" || hidden.has_extension() ||
      !hidden.extension().empty())
    return 4;
  if (hidden.replace_extension(".bak") != "C:dir/.profile.bak")
    return 5;
  Path stream("dir/:stream");
  if (!stream.has_filename() || stream.has_stem() || stream.has_extension())
    return 6;
  Path dots("dir/..:info");
  if (dots.stem() != ".." || dots.has_extension())
    return 7;
  Path empty_ext("C:/file.::$DATA");
  if (empty_ext.extension() != "." || empty_ext.replace_extension() != "C:/file")
    return 8;
#else
  if (p.stem() != "entry.tar.gz:preview" || p.extension() != ".txt")
    return 9;
  p.replace_extension("log");
  if (p != Path(u8"树/entry.tar.gz:preview.log") || Path(":s").stem() != ":s")
    return 10;
#endif
  return 42;
}

/* cf-test
purpose = "Convert non-BMP characters across encodings and read a quoted path from a stream."
clauses = ["fs.path.io", "fs.path.type.cvt", "fs.path.native.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <sstream>
int main() {
  using P = std::filesystem::path;
  P a = u8"Hello 文件/🎯";
  if (a.u32string() != U"Hello 文件/🎯" || a.u16string() != u"Hello 文件/🎯")
    return 1;
  P b(a.wstring());
  P c;
  std::stringstream s;
  s << b;
  s >> c;
  if (b != a || c != a)
    return 2;
  if (s.str() != "\"Hello 文件/🎯\"")
    return 3;
  return 42;
}

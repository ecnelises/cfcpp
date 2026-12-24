/* cf-test
purpose = "Retain both paths across exception copies and reject a non-scalar UTF-32 input."
clauses = ["fs.filesystem.error.members", "fs.path.type.cvt"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  auto ec = std::make_error_code(std::errc::file_exists);
  fs::path p("a"), q("b");
  fs::filesystem_error err("rename", p, q, ec);
  p.clear();
  auto copy = err;
  if (copy.path1() != "a" || copy.path2() != q || copy.code() != ec)
    return 1;
  if (std::string_view(copy.what()).find("rename") == std::string_view::npos)
    return 2;
  try {
    char32_t invalid[] = {0xd800, 0};
    fs::path bad(invalid);
    return 3;
  } catch (const fs::filesystem_error &e) {
    if (e.code() != std::errc::illegal_byte_sequence || !e.path1().empty())
      return 4;
  }
  return 42;
}

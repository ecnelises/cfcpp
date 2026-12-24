/* cf-test
purpose = "Expose path formatting only in C++26 and keep directory and copy flags distinct."
clauses = ["fs.filesystem.syn", "fs.enum.dir.opts", "fs.enum.copy.opts", "fs.enum.perm.opts"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
static_assert(__cpp_lib_filesystem == 201703L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_format_path == 202506L);
#elif defined(__cpp_lib_format_path)
#error premature path formatting
#endif
#include <filesystem>
namespace fs = std::filesystem;
constexpr auto flags =
    fs::copy_options::recursive | fs::copy_options::skip_existing;
static_assert((flags & fs::copy_options::recursive) ==
              fs::copy_options::recursive);
int main() {
  auto p = fs::perm_options::nofollow;
  p |= fs::perm_options::add;
  p ^= fs::perm_options::nofollow;
  if (p != fs::perm_options::add)
    return 1;
  auto d = fs::directory_options::follow_directory_symlink |
           fs::directory_options::skip_permission_denied;
  d &= ~fs::directory_options::follow_directory_symlink;
  if (d != fs::directory_options::skip_permission_denied)
    return 2;
  return fs::space_info{1, 2, 3} == fs::space_info{1, 2, 3} ? 42 : 3;
}

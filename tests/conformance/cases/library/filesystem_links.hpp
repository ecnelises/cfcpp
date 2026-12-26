#include <filesystem>

// The runner sets these only when independent native operations in the
// same working tree failed with the corresponding Windows errors.
#ifdef TEST_DENY_SYMLINK
constexpr bool symbolic = false;
#else
constexpr bool symbolic = true;
#endif
#ifdef TEST_DENY_HARDLINK
constexpr bool hard = false;
#else
constexpr bool hard = true;
#endif

bool created(const std::filesystem::path &link, std::error_code ec,
             bool is_hard = false) {
  namespace fs = std::filesystem;
  if (is_hard ? hard : symbolic)
    return !ec;
  if (!ec || fs::symlink_status(link).type() != fs::file_type::not_found)
    return false;
#ifdef __CFCPP__
  return ec == (is_hard ? std::errc::permission_denied
                        : std::errc::operation_not_permitted);
#else
  return true;
#endif
}

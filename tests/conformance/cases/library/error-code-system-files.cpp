/* cf-test
purpose = "Native file errors compare equal to their portable conditions without changing the original code."
clauses = ["syserr.errcat.objects", "syserr.compare", "syserr.errcode.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <system_error>
bool maps(int value, std::errc condition) {
  std::error_code code(value, std::system_category());
  return code == condition && condition == code && code.value() == value &&
         code.default_error_condition() == std::make_error_condition(condition) &&
         code.category() == std::system_category();
}
int main() {
#ifdef _WIN32
  constexpr int denied = 5, exists = 183, full = 112, missing = 3;
#else
  constexpr int denied = EACCES, exists = EEXIST, full = ENOSPC, missing = ENOENT;
#endif
  if (!maps(denied, std::errc::permission_denied) ||
      !maps(exists, std::errc::file_exists) ||
      !maps(full, std::errc::no_space_on_device) ||
      !maps(missing, std::errc::no_such_file_or_directory))
    return 1;
  return std::make_error_code(std::errc::io_error).value() == EIO ? 42 : 2;
}

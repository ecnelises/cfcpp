/* cf-test
purpose = "Compare file status records and check permission masks, unknown types and missing files."
clauses = ["fs.class.file.status", "fs.file.status.cons", "fs.file.status.obs", "fs.file.status.mods", "fs.enum.perms", "fs.op.is.other"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
using namespace std::filesystem;
static_assert((perms::owner_all | perms::group_all | perms::others_all) ==
              perms::all);
static_assert((perms::mask & ~perms::all) ==
              (perms::set_uid | perms::set_gid | perms::sticky_bit));
static_assert(static_cast<unsigned>(perms::unknown) == 0xffff);
static_assert(
    std::is_same_v<file_time_type, std::chrono::file_clock::time_point>);
int main() {
  file_status f;
  if (status_known(f) || exists(f) || f.permissions() != perms::unknown)
    return 1;
  f.type(file_type::not_found);
  if (!status_known(f) || exists(f) || is_other(f))
    return 2;
  f.type(file_type::regular);
  f.permissions(perms::owner_read);
  if (!is_regular_file(f) || is_directory(f) || is_other(f))
    return 3;
  if (f != file_status(file_type::regular, perms::owner_read))
    return 4;
  if (!is_other(file_status(file_type::unknown)) ||
      !is_other(file_status(file_type::socket)))
    return 5;
  if (is_other(file_status(file_type::symlink)))
    return 6;
  return 42;
}

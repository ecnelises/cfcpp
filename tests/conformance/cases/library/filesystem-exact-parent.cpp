/* cf-test
purpose = "Keep the original volume root when creating nested directories and normalizing a missing suffix."
clauses = ["fs.op.create.directories", "fs.op.canonical", "fs.op.weakly.canonical", "fs.op.remove.all"]
hosted = true
mode = "run"
result = 42
*/
#include <filesystem>
#include <fstream>
#include <string>
namespace fs = std::filesystem;
using P = fs::path;

// A Windows extended path preserves spaces and periods at component ends.
P exact_root() {
  auto root = fs::current_path();
#ifdef _WIN32
  auto text = root.native();
  if (text.starts_with(L"\\\\?\\"))
    return root;
  if (text.starts_with(L"\\\\"))
    return P(std::wstring(L"\\\\?\\UNC\\") + text.substr(2));
  return P(std::wstring(L"\\\\?\\") + text);
#else
  return root;
#endif
}
int check(P dir) {
  std::error_code ec;
  auto child = dir / "nested" / "item";
  if (!fs::create_directories(child, ec) || ec || !fs::is_directory(child, ec))
    return 2;
  if (fs::exists("tree/nested", ec) || ec)
    return 3;
  if (fs::create_directories(child, ec) || ec)
    return 4;
  auto full = fs::canonical(child, ec);
  if (ec || !fs::equivalent(child, full, ec))
    return 5;
  auto tail = fs::weakly_canonical(dir / "missing" / ".." / "next", ec);
  if (ec || tail.filename() != "next" ||
      !fs::equivalent(tail.parent_path(), dir, ec))
    return 6;
  auto future = fs::weakly_canonical(exact_root() / "tree." / "later ", ec);
  if (ec || !fs::create_directory(future, ec) || ec ||
      !fs::is_directory(dir / "later ", ec))
    return 7;
  return !fs::exists(dir / "later", ec) && !ec ? 42 : 8;
}
int main() {
  if (!fs::create_directory("tree"))
    return 1;
  auto dir = exact_root() / "tree.";
  int result = check(dir);
  std::error_code ec;
  auto count = fs::remove_all(dir, ec);
  if (result != 42)
    return result;
  return count == 4 && !ec && fs::is_empty("tree") ? 42 : 9;
}

/* cf-test
purpose = "Preserve file identity through canonical paths when names differ only in trailing spaces or periods."
clauses = ["fs.op.canonical", "fs.op.weakly.canonical", "fs.op.equivalent"]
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
int main() {
  auto root = exact_root();
  {
    std::ofstream("report", std::ios::binary) << "a";
  }
  int result = 42;
  for (auto name : {"report.", "report ", "report.."}) {
    P file = root / name;
    {
      std::ofstream out(file, std::ios::binary);
      if (!(out << "42"))
        return 1;
    }
    std::error_code ec;
    auto canon = fs::canonical(file, ec);
    if (ec || !fs::equivalent(canon, file, ec) || ec ||
        fs::file_size(canon, ec) != 2)
      result = 2;
    auto weak = fs::weakly_canonical(file, ec);
    if (ec || !fs::equivalent(weak, file, ec) || ec)
      result = 3;
    if (!fs::remove(file, ec) || ec || fs::file_size("report", ec) != 1)
      result = 4;
    if (result != 42)
      break;
  }
  return result;
}

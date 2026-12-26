// Run from an isolated temporary working directory.
#include <cerrno>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

static fs::path bucket(const fs::path &base, unsigned i) {
  return base / std::to_string(i / 64) / std::to_string((i / 8) % 8);
}
static fs::path name(const fs::path &base, unsigned i) {
  return bucket(base, i) / std::to_string(i % 8);
}
static char value(unsigned i, unsigned j) {
  return char((i * 137 + 5 * j + (j >> 3)) & 255);
}
int main() {
  const fs::path root = "tree";
  if (!fs::create_directory(root))
    return 1;
  auto src = root / "src", dest = root / "dest";
  for (unsigned i = 0; i < 1024; ++i) {
    if (i % 8 == 0 && !fs::create_directories(bucket(src, i)))
      return 2;
    char data[513];
    for (unsigned j = 0; j < sizeof(data); ++j)
      data[j] = value(i, j);
    std::ofstream out(name(src, i), std::ios::binary);
    out.write(data, sizeof(data));
    out.close();
    if (!out)
      return 3;
  }
  std::error_code ec;
  fs::create_directory_symlink("..", src / "0" / "back", ec);
#ifdef TEST_DENY_SYMLINK
  if (ec.value() != EPERM)
    return 12;
#else
  if (ec)
    return 12;
#endif
  bool symlink = !ec;
  fs::create_hard_link(name(src, 0), src / "alias", ec);
#ifdef TEST_DENY_HARDLINK
  if (ec.value() != EACCES)
    return 13;
#else
  if (ec)
    return 13;
#endif
  bool hardlink = !ec;
  fs::copy(src, dest,
           fs::copy_options::recursive | fs::copy_options::copy_symlinks);
  if (fs::hard_link_count(name(src, 0)) != 1u + hardlink ||
      fs::hard_link_count(name(dest, 0)) != 1)
    return 4;
  for (unsigned i = 0; i < 1024; ++i) {
    char data[513];
    std::ifstream in(name(dest, i), std::ios::binary);
    in.read(data, sizeof(data));
    if (!in || in.peek() != -1)
      return 5;
    for (unsigned j = 0; j < sizeof(data); ++j)
      if (data[j] != value(i, j))
        return 6;
  }
  if (symlink && fs::read_symlink(dest / "0" / "back") != "..")
    return 7;
  unsigned dirs = 0, links = 0, files = 0;
  for (const auto &entry : fs::recursive_directory_iterator(root)) {
    if (entry.is_symlink())
      ++links;
    else if (entry.is_directory())
      ++dirs;
    else if (entry.is_regular_file() && entry.file_size() == 513)
      ++files;
    else
      return 8;
  }
  if (dirs != 290 || links != 2u * symlink || files != 2048u + 2u * hardlink)
    return 9;
  auto p = root / "deep";
  for (int i = 0; i < 128; ++i)
    p /= "child";
  fs::create_directories(p);
  auto file = p / ".." / "child" / "payload";
  auto copy = fs::absolute(p) / "copy";
  {
    std::ofstream out(file, std::ios::binary);
    out << "data";
    if (!out)
      return 14;
  }
  if (!fs::copy_file(file, copy) || fs::file_size(copy) != 4)
    return 15;
  fs::rename(copy, p / "renamed");
  if (!fs::remove(file) || !fs::remove(p / "renamed"))
    return 16;
  fs::rename(root / "deep", root / "moved");
  int depth = 0;
  for (auto i = fs::recursive_directory_iterator(root / "moved");
       i != fs::recursive_directory_iterator(); ++i)
    if (!i->is_directory() || i.depth() != depth++)
      return 10;
  if (depth != 128 || fs::remove_all(root) != dirs + links + files + 130)
    return 11;
  std::puts("1024 binary copies and 128 directory levels");
}

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" {
int mkdir(const char *, unsigned);
int chmod(const char *, unsigned);
int chdir(const char *);
char *getcwd(char *, std::size_t);
char *realpath(const char *, char *);
int link(const char *, const char *);
int symlink(const char *, const char *);
int truncate(const char *, long);
void *opendir(const char *);
void *readdir(void *);
int closedir(void *);
}

int main() {
  auto sample = std::fopen("/tmp/data", "wb");
  if (std::getenv("HOME") || !sample || std::fclose(sample))
    return 1;
  if (mkdir("base", 0700) || mkdir("base/a", 0700) || chdir("base/a"))
    return 2;
  if (symlink("base/a", "/alias") || symlink("../../alias", "up"))
    return 3;
  char path[256];
  if (!realpath("up/../a", path) || std::strcmp(path, "/base/a"))
    return 4;
  if (std::remove("/alias/") == 0 || errno != ENOTDIR ||
      !realpath("/alias", path))
    return 5;
  if (std::rename("/base", "/new") || !getcwd(path, sizeof(path)) ||
      std::strcmp(path, "/new/a"))
    return 6;
  if (getcwd(path, 2) || errno != ERANGE || std::fopen("/alias/file", "wb") ||
      errno != ENOENT)
    return 7;
  if (symlink("cycle2", "cycle1") || symlink("cycle1", "cycle2") ||
      realpath("cycle2", path) || errno != ELOOP)
    return 8;
  auto file = std::fopen("file", "w+b");
  if (!file || std::fputs("hello", file) < 0 || std::fflush(file) ||
      link("file", "other"))
    return 9;
  if (chmod(".", 0500) || std::remove("other") == 0 || errno != EACCES ||
      mkdir("private", 0700) == 0 || errno != EACCES || std::fopen("x", "wb") ||
      errno != EACCES || link("file", "third") == 0 || errno != EACCES ||
      chmod(".", 0700))
    return 10;
  if (truncate("other", 2) || std::remove("other") || std::remove("file"))
    return 11;
  std::rewind(file);
  if (std::fgetc(file) != 'h' || std::fgetc(file) != 'e' ||
      std::fgetc(file) != EOF || std::fclose(file))
    return 12;
  if (mkdir("empty", 0700))
    return 13;
  auto dir = opendir("empty");
  if (!dir || std::remove("empty") || mkdir("empty", 0700) ||
      mkdir("empty/nested", 0700) || readdir(dir) || closedir(dir))
    return 14;
  // Reuse storage after dropping the final reference to an unlinked file.
  for (int i = 0; i < 32; ++i) {
    auto f = std::fopen("page", "wb");
    if (!f || truncate("page", 98304) || std::remove("page") || std::fclose(f))
      return 15;
  }
  return 42;
}

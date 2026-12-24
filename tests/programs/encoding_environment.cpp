#include <clocale>
#include <cstdio>
#include <cstring>
#include <locale>
#include <text_encoding>

int main() {
  using E = std::text_encoding;
  auto env = E::environment();
  std::printf("%s\n", env.name());
  std::setlocale(LC_ALL, "C.UTF-8");
  if (env != E::environment() || env != std::locale("").encoding())
    return 1;
  if (E::environment_is<E::UTF8>() != (env == E::UTF8))
    return 2;
  std::setlocale(LC_ALL, "");
  bool utf8 = !std::strcmp(std::setlocale(LC_CTYPE, nullptr), "C.UTF-8");
  return utf8 == (env == E::UTF8) ? 0 : 3;
}

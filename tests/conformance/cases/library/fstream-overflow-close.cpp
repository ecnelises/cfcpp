/* cf-test
purpose = "Detect failure of the final virtual overflow and close the file."
clauses = ["filebuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
struct F : std::filebuf {
  int_type overflow(int_type c = traits_type::eof()) override {
    if (c == traits_type::eof())
      return traits_type::eof();
    return std::filebuf::overflow(c);
  }
};
int main() {
  F x;
  x.pubsetbuf(nullptr, 0);
  if (!x.open("f", std::ios::out) || x.sputc('*') != '*')
    return 1;
  return !x.close() && !x.is_open() ? 42 : 2;
}

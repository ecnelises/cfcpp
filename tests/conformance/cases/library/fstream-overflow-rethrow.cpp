/* cf-test
purpose = "Propagate a final overflow exception after detaching an unbuffered file."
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
      throw 42;
    return std::filebuf::overflow(c);
  }
};
int main() {
  F x;
  x.pubsetbuf(nullptr, 0);
  if (!x.open("f", std::ios::out) || x.sputc('*') != '*')
    return 1;
  try {
    x.close();
  } catch (int v) {
    return x.is_open() ? 2 : v;
  }
  return 3;
}

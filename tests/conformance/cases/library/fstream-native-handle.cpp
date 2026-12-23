/* cf-test
purpose = "Expose the same native file handle in the stream and its buffer after a move."
clauses = ["file.native","filebuf.members"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::fstream f("hello", std::ios::in | std::ios::out | std::ios::trunc);
  static_assert(noexcept(f.native_handle()));
  using H = std::fstream::native_handle_type;
  H handle = f.native_handle();
  std::fstream x(std::move(f));
  return x.is_open() && x.native_handle() == handle &&
                 x.rdbuf()->native_handle() == handle
             ? 42
             : 1;
}

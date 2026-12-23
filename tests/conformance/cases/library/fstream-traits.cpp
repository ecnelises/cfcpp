/* cf-test
purpose = "Check file stream ownership, initial state, and typed buffer access."
clauses = ["filebuf.cons","ifstream.cons","fstream.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
#include <type_traits>
int main() {
  static_assert(!std::is_copy_constructible_v<std::filebuf>);
  static_assert(std::is_move_constructible_v<std::ifstream>);
  static_assert(std::is_move_assignable_v<std::fstream>);
  std::ifstream s;
  const auto &cs = s;
  static_assert(std::is_same_v<decltype(cs.rdbuf()), std::filebuf *>);
  return !cs.is_open() && cs.rdbuf() != nullptr && s.good() ? 42 : 1;
}

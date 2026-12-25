#include <fmt/format.h>
int main() {
  auto text = fmt::format("answer = {}", 42);
  return text == "answer = 42" ? 0 : 1;
}

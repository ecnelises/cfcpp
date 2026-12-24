#include <format>
#include <string>
#include <string_view>
int main() {
  std::string_view name = "item";
  return std::format("{} {:04x}", name, 42) == "item 002a" ? 42 : 0;
}

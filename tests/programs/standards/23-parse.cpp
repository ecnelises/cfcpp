#include <charconv>
#include <expected>
#include <string_view>
#include <system_error>

std::expected<int, std::errc> parse(std::string_view s) {
  int value = 0;
  auto last = s.data() + s.size();
  auto [end, ec] = std::from_chars(s.data(), last, value);
  if (ec != std::errc{})
    return std::unexpected(ec);
  if (end != last)
    return std::unexpected(std::errc::invalid_argument);
  return value;
}
int main() {
  if (parse("x") || parse("21x"))
    return 1;
  return parse("21").transform([](int x) { return x * 2; }).value_or(0);
}

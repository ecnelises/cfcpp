/* cf-test
purpose = "C++26 std::runtime_format bypasses compile-time format-string checking and validates at runtime and in constexpr."
clauses = ["format.fmt.string", "format.functions", "format.error"]
mode = "run"
result = 0
years = [26]
hosted = true
*/
#include <format>
#include <print>
#include <string>
#include <string_view>
#include <type_traits>

static_assert(!std::is_copy_constructible_v<std::runtime_format_string<char>>);
static_assert(!std::is_copy_assignable_v<std::runtime_format_string<char>>);
static_assert(!std::is_move_constructible_v<std::runtime_format_string<char>>);

template <class Sv>
constexpr bool can_print_runtime = requires(Sv sv) {
  std::print(std::runtime_format(sv), 1);
  std::println(std::runtime_format(sv), 1);
};
static_assert(can_print_runtime<std::string_view>);

constexpr bool check_constexpr() {
  std::string_view sv = "v={:02}";
  auto s = std::format(std::runtime_format(sv), 9);
  if (s != "v=09")
    return false;
  if (std::formatted_size(std::runtime_format(sv), 9) != 4)
    return false;
  return true;
}
static_assert(check_constexpr());

int main() {
  std::string fmt = "x={:03}";
  if (std::format(std::runtime_format(fmt), 42) != "x=042")
    return 1;
  if (std::formatted_size(std::runtime_format(fmt), 42) != 5)
    return 2;

  std::string out;
  std::format_to(std::back_inserter(out), std::runtime_format(fmt), 7);
  if (out != "x=007")
    return 3;

  char buf[4]{};
  auto res = std::format_to_n(buf, 3, std::runtime_format(fmt), 42);
  if (res.size != 5 || std::string_view(buf, 3) != "x=0")
    return 4;

  std::wstring wfmt = L"w={}";
  if (std::format(std::runtime_format(wfmt), 7) != L"w=7")
    return 5;

  bool caught_type = false;
  try {
    (void)std::format(std::runtime_format("{} {:s}"), 1, 2);
  } catch (const std::format_error &) {
    caught_type = true;
  }
  if (!caught_type)
    return 6;

  bool caught_mix = false;
  try {
    (void)std::format(std::runtime_format("{0} {}"), 1, 2);
  } catch (const std::format_error &) {
    caught_mix = true;
  }
  if (!caught_mix)
    return 7;

  return 0;
}

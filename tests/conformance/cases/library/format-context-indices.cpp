/* cf-test
purpose = "A manually created parse context tracks automatic indices and diagnoses a switch to manual."
clauses = ["format.parse.ctx", "format.string.std"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
int main() {
  char c = 'A';
  int i = 3;
  std::format_parse_context a("X");
  if (a.next_arg_id() != 0 || a.next_arg_id() != 1)
    return 1;
  try {
    a.check_arg_id(0);
    return 2;
  } catch (const std::format_error &) {
  }
  auto s = std::format("{} {:?} {:>{}}", c, c, 9, i);
  return s == "A 'A'   9" ? 42 : 3;
}

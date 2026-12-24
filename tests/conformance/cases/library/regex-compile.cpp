/* cf-test
purpose = "Preserve the previous program on a failed assignment and store large counts compactly."
clauses = ["re.regex.construct", "re.regex.assign", "re.regex.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::regex r("(ab)c(?:a)(?=(d))\\2");
  if (r.mark_count() != 2)
    return 1;
  auto copy = r;
  try {
    r.assign("[a-z]{5,2}");
    return 2;
  } catch (const std::regex_error &e) {
    if (e.code() != std::regex_constants::error_badbrace)
      return 3;
  }
  if (r.mark_count() != 2)
    return 4;
  r.assign("\\(a\\)\\1", r.basic);
  if (r.mark_count() != 1 || copy.mark_count() != 2)
    return 5;
  r.assign("[[:digit:]]+|a{12345678}", r.extended);
  std::regex x{"(\\w+)\\s*\\1", std::regex::nosubs};
  if (x.mark_count())
    return 6;
  return 42;
}

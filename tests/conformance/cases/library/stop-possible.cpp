/* cf-test
purpose = "A token can outlive all sources and retain its identity after stopping becomes impossible."
clauses = ["stoptoken.mem", "stopsource.cons", "stopsource.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
int main() {
  std::stop_token t;
  if (t.stop_possible())
    return 1;
  {
    std::stop_source s;
    t = s.get_token();
    {
      auto s2 = s;
      if (s2 != s || !s2.stop_possible())
        return 2;
      s = std::stop_source(std::nostopstate);
      if (!t.stop_possible() || s.stop_possible())
        return 3;
    }
    if (t.stop_possible())
      return 4;
  }
  return !t.stop_possible() && t != std::stop_token{} ? 42 : 5;
}

/* cf-test
purpose = "Copy, swap and move preserve source and token identity while moved-from objects are disengaged."
clauses = ["stopsource.cons", "stopsource.mem", "stoptoken.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <stop_token>
#include <utility>
int main() {
  std::stop_source a, b(std::nostopstate);
  auto t = a.get_token();
  std::stop_token u;
  if (b.stop_requested() || b.request_stop() || b.get_token() != u)
    return 1;
  std::swap(a, b);
  t.swap(u);
  if (a.stop_possible() || u != b.get_token() || t.stop_possible())
    return 2;
  auto c = std::move(b);
  t = std::move(u);
  if (b.stop_possible() || u.stop_possible() || t != c.get_token())
    return 3;
  a = c;
  a = std::move(a);
  t = t;
  if (a != c || !c.request_stop())
    return 4;
  c = std::stop_source(std::nostopstate);
  a = std::stop_source(std::nostopstate);
  return t.stop_possible() && t.stop_requested() ? 42 : 5;
}

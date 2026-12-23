/* cf-test
purpose = "Clear prior failures on open and report an attempted second close."
clauses = ["ifstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::ifstream s("missing");
  if (!s.fail() || s.is_open())
    return 1;
  {
    std::ofstream t("x");
    t << '*';
  }
  s.open("x");
  if (!s.good() || !s.is_open())
    return 2;
  int x = s.get();
  s.close();
  if (s.fail())
    return 3;
  s.close();
  return s.fail() ? x : 4;
}

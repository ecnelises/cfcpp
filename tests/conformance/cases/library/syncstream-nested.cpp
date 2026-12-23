/* cf-test
purpose = "Wrap an existing destination again and preserve whole output groups."
clauses = ["syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream b;
  {
    std::osyncstream a(b);
    a << "ab";
    {
      std::osyncstream c(a.get_wrapped());
      c << "12";
    }
    a << "cd";
  }
  return b.str() == "12abcd" ? 42 : 1;
}

/* cf-test
purpose = "The offset-only manipulator passes a typed null abbreviation to an ADL customization."
clauses = ["time.parse"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

namespace app {
struct R {
  int n;
};
void from_stream(std::istream &in, const char *, R &v, std::string *name,
                 minutes *offset) {
  in >> v.n;
  if (!name)
    *offset = minutes(v.n);
}
void from_stream(std::istream &in, const char *, R &v, std::string *name) {
  in >> v.n;
  *name = "named";
}
} // namespace app
int main() {
  std::istringstream s("28 14");
  app::R r;
  std::string name;
  minutes shift;
  auto *p = &(s >> parse(std::string("%"), r, shift) >>
              parse(std::string("%"), r, name));
  return p == &s && name == "named" && shift.count() + r.n == 42 ? 42 : 1;
}

/* cf-test
purpose = "Follow an indirect call through user functions defined in separate translation units."
clauses = ["stacktrace.basic.cons", "stacktrace.entry.query", "basic.link"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
units = ["units/trace-units.cc"]
*/
#include <stacktrace>
std::stacktrace middle(std::stacktrace (*)());
std::stacktrace leaf() { return std::stacktrace::current(); }
int main() {
  auto s = middle(leaf);
  if (s.size() != 3 ||
      s[1].source_file().find("trace-units.cc") == std::string::npos)
    return 1;
  return s[0].description() == "leaf" && s[1].description() == "middle" &&
                 s[2].description() == "main"
             ? 42
             : 2;
}

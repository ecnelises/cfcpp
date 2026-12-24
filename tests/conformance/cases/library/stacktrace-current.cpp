/* cf-test
purpose = "Keep presumed source coordinates and the active user functions in last-call-first order."
clauses = ["stacktrace.basic.cons", "stacktrace.general", "stacktrace.entry.query", "stacktrace.entry.obs"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
namespace project {
std::stacktrace capture() {
#line 183 "capture.cc"
  return std::stacktrace::current();
}
} // namespace project
int main() {
#line 317 "driver.cc"
  auto t = project::capture();
  if (t.size() != 2 || !t[0] || !t[1])
    return 1;
  if (t[0].source_file() != "capture.cc" || t[0].source_line() != 183 ||
      t[0].description() != "project::capture")
    return 2;
  return t[1].source_file() == "driver.cc" && t[1].source_line() == 317 &&
                 t[1].description() == "main" &&
                 t[0].native_handle() != t[1].native_handle()
             ? 42
             : 3;
}

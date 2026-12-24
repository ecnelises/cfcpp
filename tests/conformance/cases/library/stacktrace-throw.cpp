/* cf-test
purpose = "Report the active caller during exception cleanup and discard completed activations afterward."
clauses = ["stacktrace.basic.cons", "except.ctor"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
std::stacktrace during;
struct Guard {
  ~Guard() { during = std::stacktrace::current(); }
};
void fail() {
  Guard g;
  throw 1;
}
int main() {
  try {
    fail();
    return 1;
  } catch (int) {
  }
  auto after = std::stacktrace::current();
  if (during.size() != 3 || during[1].description() != "fail" ||
      during[2].description() != "main")
    return 2;
  return after.size() == 1 && after[0].description() == "main" ? 42 : 3;
}

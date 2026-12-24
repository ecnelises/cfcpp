/* cf-test
purpose = "Reset the active chain on nonlocal transfer and publish a fresh call site after resumption."
clauses = ["stacktrace.basic.cons", "csetjmp.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <csetjmp>
#include <stacktrace>
std::jmp_buf point;
void nested(int n) {
  if (n)
    nested(n - 1);
  std::longjmp(point, 1);
}
std::stacktrace resume() {
  if (setjmp(point) == 0)
    nested(7);
  return std::stacktrace::current();
}
int main() {
  auto s = resume();
  return s.size() == 2 && s[0].description() == "resume" &&
                 s[1].description() == "main"
             ? 42
             : 1;
}

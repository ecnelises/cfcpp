/* cf-test
purpose = "Persist an independent call sequence after the capturing thread exits."
clauses = ["stacktrace.basic.cons", "thread.thread.member", "basic.stc.thread"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
#include <thread>
std::stacktrace worker;
void leaf() { worker = std::stacktrace::current(); }
void run() { leaf(); }
int main() {
  std::thread t(run);
  auto s = std::stacktrace::current();
  t.join();
  if (s.size() != 1 || s[0].description() != "main" || worker.size() != 2)
    return 1;
  return worker[0].description() == "leaf" &&
                 worker[1].description() == "run" &&
                 !worker[0].source_file().empty()
             ? 42
             : 2;
}

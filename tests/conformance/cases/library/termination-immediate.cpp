/* cf-test
purpose = "Bypass all exit handlers and storage-duration destructors with _Exit."
clauses = ["support.start.term"]
mode = "run"
hosted = true
result = 42
*/
#include <cstdio>
#include <cstdlib>

void report() {
  std::puts("unexpected cleanup");
  std::fflush(stdout);
}
struct Marker {
  ~Marker() { report(); }
};
Marker global;
int main() {
  Marker local;
  thread_local Marker per_thread;
  if (std::atexit(report) || std::at_quick_exit(report))
    return 1;
  std::_Exit(42);
}

/* cf-test
purpose = "Interleave static destruction with registered callbacks after thread-local cleanup."
clauses = ["basic.start.term", "support.start.term", "basic.start.main"]
mode = "run"
hosted = true
result = 42
stdout = "automatic\nthread\nlast\nlocal\nfirst\nglobal\n"
*/
#include <cstdio>
#include <cstdlib>

struct Marker {
  const char *text;
  explicit Marker(const char *s) : text(s) {}
  ~Marker() { std::puts(text); }
};
Marker global("global");
void first() { std::puts("first"); }
void last() { std::puts("last"); }
void wrong() { std::puts("quick"); }
int main() {
  Marker automatic("automatic");
  if (std::atexit(first))
    return 1;
  static Marker local("local");
  thread_local Marker per_thread("thread");
  if (std::at_quick_exit(wrong) || std::atexit(last))
    return 2;
  return 42;
}

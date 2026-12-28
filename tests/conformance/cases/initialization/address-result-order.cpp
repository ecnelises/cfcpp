/* cf-test
purpose = "Rank the final function pointer conversion after each candidate selects from a free, static or member overload set."
clauses = ["over.over", "over.ics.rank", "conv.fctptr"]
mode = "run"
result = 42
*/
int read(int n) noexcept { return n; }
long read(long n) { return n; }
struct Value {
  static int get(int n) noexcept { return n; }
  static int get() { return 0; }
  int fetch(int n) const noexcept { return n; }
  int fetch(long) { return 0; }
};
int choose(int (*)(int)) { return 0; }
int choose(int (*)(int) noexcept) { return 10; }
int method(int (Value::*)(int) const) { return 0; }
int method(int (Value::*)(int) const noexcept) { return 12; }
int main() {
  return choose(read) + choose(&read) + choose(&Value::get) +
         method(&Value::fetch);
}

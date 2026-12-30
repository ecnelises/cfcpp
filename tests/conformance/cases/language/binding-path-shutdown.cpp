/* cf-test
purpose = "Run only the selected destructors in reverse order of completed initialization."
clauses = ["basic.start.term", "class.temporary"]
mode = "run"
result = 42
stdout = "BA"
hosted = true
*/
extern "C" int putchar(int);
struct Log {
  int tag, a, b;
  ~Log() { putchar(tag); }
};
bool on() { return true; }
const int &first = on() ? Log{'A', 20, 0}.a : Log{'X', 1, 0}.b;
int main() {
  static const int &second = on() ? Log{'B', 0, 22}.b : Log{'Y', 2, 0}.a;
  return first + second;
}

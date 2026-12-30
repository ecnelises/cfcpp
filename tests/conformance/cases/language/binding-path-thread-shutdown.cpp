/* cf-test
purpose = "Destroy two thread owners in reverse order before static destruction."
clauses = ["basic.start.term", "basic.stc.thread"]
mode = "run"
result = 42
stdout = "CBA"
hosted = true
*/
extern "C" int putchar(int);
struct Log {
  int tag, a, b;
  ~Log() { putchar(tag); }
};
bool on() { return false; }
const int &first = on() ? Log{'X', 0, 1}.b : Log{'A', 20, 0}.a;
thread_local const int &second = on() ? Log{'Y', 2, 0}.a : Log{'B', 0, 22}.b;
int main() {
  int result = first + second;
  static thread_local const int &last =
      on() ? Log{'Z', 0, 3}.b : Log{'C', 0, 0}.a;
  return result + last;
}

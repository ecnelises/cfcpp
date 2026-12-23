/* cf-test
purpose = "Thread destructors run in reverse completion order before static destructors."
clauses = ["basic.stc.thread", "basic.start.term"]
mode = "run"
result = 42
hosted = true
stdout = "ABCD"
*/
extern "C" int putchar(int);
struct Print {
  int id;
  ~Print() { putchar(id); }
};
Print last{'D'};
thread_local Print first{'C'};
void f() {
  thread_local Print second{'B'};
  thread_local Print third{'A'};
}
int main() {
  if (first.id != 'C')
    return 1;
  f();
  f();
  return 42;
}

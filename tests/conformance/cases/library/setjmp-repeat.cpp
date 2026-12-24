/* cf-test
purpose = "Reuse a live context without evaluating its buffer argument a second time."
clauses = ["csetjmp.syn"]
mode = "run"
result = 42
*/
#include <csetjmp>
std::jmp_buf env;
int calls, visits;
auto get() -> std::jmp_buf & {
  ++calls;
  return env;
}
int main() {
  setjmp(get());
  ++visits;
  if (visits < 42)
    std::longjmp(env, visits);
  return calls == 1 ? visits : 1;
}

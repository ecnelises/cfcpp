/* cf-test
purpose = "Jump over an inner continuation and retain the older one for a second transfer."
clauses = ["csetjmp.syn"]
mode = "run"
result = 42
*/
#include <csetjmp>
std::jmp_buf outer;
int step;
void nested() {
  std::jmp_buf inner;
  if (setjmp(inner) == 0)
    std::longjmp(inner, 1);
  ++step;
  std::longjmp(outer, 2);
}
int main() {
  switch (setjmp(outer)) {
  case 0:
    nested();
    return 1;
  case 2:
    ++step;
    std::longjmp(outer, 3);
  case 3:
    return step == 2 ? 42 : 2;
  default:
    return 3;
  }
}

/* cf-test
purpose = "A zero system error code is equivalent to the default generic condition."
clauses = ["syserr.errcode.constructors","syserr.errcondition.constructors","syserr.errcat.objects"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  std::error_code e;
  std::error_condition c;
  return !e && !c && e == c && c == e &&
                 e.category() == std::system_category() &&
                 c.category() == std::generic_category()
             ? 42
             : 1;
}

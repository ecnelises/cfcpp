/* cf-test
purpose = "Read the old data to completion before committing an allocation for self-append."
clauses = ["string.append","string.op.append","string.require"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string x(26, 'q');
  x += x;
  x.append(x.data() + 5, 19);
  return x.size() == 71 && x[70] == 'q' && !x[71] ? 42 : 1;
}

/* cf-test
purpose = "A null stream buffer sets badbit during initialization."
clauses = ["basic.ios.cons","iostate.flags"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios stream(nullptr);
  return stream.bad() && stream.fail() && !stream.good() && stream.fill() == ' '
             ? 42
             : 0;
}

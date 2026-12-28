/* cf-test
purpose = "Keep different function template signatures from separate modules distinct."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_ftpover.cppm"]
mode = "run"
result = 42
*/
import attach_cross_ftpover;
template<class T> int sum(T *n) { return *n + 1; }
int main() {
  int y = 41;
  return sum(&y);
}

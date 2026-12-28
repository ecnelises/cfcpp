/* cf-test
purpose = "Complete a globally attached class in an importing translation unit."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_recordext.cppm"]
mode = "run"
result = 42
*/
import attach_cross_recordext;
struct A {
  int v;
};
int main() { return A{42}.v; }

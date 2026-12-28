/* cf-test
purpose = "Keep distinct function template overloads with value and pointer parameters after import."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fptr.cppm"]
mode = "run"
result = 42
*/
import attach_cross_fptr;
template<class U> int f(U *x) { return *x; }
int main() {
  int n = 42;
  return f(&n);
}

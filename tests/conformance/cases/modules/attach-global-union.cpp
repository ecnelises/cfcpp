/* cf-test
purpose = "Complete an imported global union template."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_union.cppm"]
mode = "run"
result = 42
*/
import attach_global_union;
template<class U> union Y {
  U x;
};
int main() {
  Y<int> y{42};
  return y.x;
}

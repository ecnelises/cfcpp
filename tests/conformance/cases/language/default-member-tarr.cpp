/* cf-test
purpose = "Evaluate a reused dependent member initializer separately per element"
clauses = ["temp.inst","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  T v;
  T k = 2 * v;
};
int main() {
  X<int> a[2] = {{10}, {11}};
  return a[0].k + a[1].k;
}

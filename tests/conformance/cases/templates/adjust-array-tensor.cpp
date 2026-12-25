/* cf-test
purpose = "Both retained dimensions can contribute independent deductions."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T, int M, int N> int read(T matrix[][M][N]) {
  return 37 + M + N;
}
int main() { int a[1][2][3]{}; return read(a); }

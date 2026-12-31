/* cf-test
purpose = "Instantiate a dependent declaration aligned by alignof."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(alignof(T)) T a = 42;
  return int(a);
}
int main() { return f<int, 16>(); }

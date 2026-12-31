/* cf-test
purpose = "Declare an aligned pointer after a constant alignment expression."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  T v = 42;
  alignas(sizeof(T) * 2) T *p = &v;
  return *p;
}
int main() { return f<int, 16>(); }

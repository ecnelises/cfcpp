/* cf-test
purpose = "Bind a local array after a type alignment with a dependent array bound."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(T) unsigned char a[sizeof(T)]{};
  a[0] = 42;
  return a[0];
}
int main() { return f<int, 16>(); }

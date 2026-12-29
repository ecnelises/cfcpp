/* cf-test
purpose = "Prefer the ordinary function without instantiating the unused template body."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f() { return T::bad; }
int f() { return 42; }
int main() {
  int (&r)() = f;
  return r();
}

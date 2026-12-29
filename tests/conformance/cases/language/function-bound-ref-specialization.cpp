/* cf-test
purpose = "Bind the explicit specialization without instantiating the primary."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f() { return T::bad; }
template<> int f<int>() { return 42; }
int main() {
  int (&r)() = f;
  return r();
}

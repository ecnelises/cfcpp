/* cf-test
purpose = "Preserve reference types from a function target when matching a type parameter."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T f(T x) { return x; }
int main() {
  int &(*p)(int &) = f;
  int i = 42;
  return &p(i) == &i ? i : 0;
}

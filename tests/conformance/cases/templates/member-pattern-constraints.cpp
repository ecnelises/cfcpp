/* cf-test
purpose = "Keep overloads with distinct associated constraints."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using V = T;
template<class T> int f(V<T>) { return 1; }
template<class U>
  requires(sizeof(U) > 1)
int f(U) {
  return 42;
}
int main() { return f(0); }

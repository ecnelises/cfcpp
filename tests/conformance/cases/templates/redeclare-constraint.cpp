/* cf-test
purpose = "Equivalent renamed constraints redeclare one overload without merging another."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T>
  requires(sizeof(T) > 1)
int f(T);
template <class T>
  requires(sizeof(T) == 1)
int f(T) {
  return 1;
}
template <class X>
  requires(sizeof(X) > 1)
int f(X v) {
  return v;
}
int main() { return f(41) + f('x'); }

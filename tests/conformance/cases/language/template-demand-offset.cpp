/* cf-test
purpose = "Implicit pointer upcasts to a secondary base adjust the address on first use."
clauses = ["temp.inst","conv.ptr","class.mi"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int n;
};
struct Pad {
  int dummy;
};
template <class T> struct X : Pad, A<T> {};
A<int> *up(X<int> *x) { return x; }
int main() {
  X<int> x{{5}, {42}};
  return up(&x)->n;
}

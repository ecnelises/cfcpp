/* cf-test
purpose = "Primary definition and partial specialization retain independent members."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X;
template <class U> struct X<U *> {
  int ptr;
};
using I = X<int>;
using P = X<int *>;
template <class U> struct X {
  int value;
};
int main() {
  I x{40};
  P p{2};
  return x.value + p.ptr;
}

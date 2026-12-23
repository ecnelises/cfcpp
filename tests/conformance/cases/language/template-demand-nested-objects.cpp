/* cf-test
purpose = "Outer class layout triggers the required member definitions from inside out."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T value;
};
struct Y;
using A = X<Y>;
using B = X<A>;
struct Y {
  int v;
};
int main() {
  B b{{{42}}};
  return b.value.value.v;
}

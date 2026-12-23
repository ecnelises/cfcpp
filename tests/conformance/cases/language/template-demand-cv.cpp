/* cf-test
purpose = "A const alias and its unqualified class share layout and member lookup."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T v;
};
using X = const A<int>;
int main() {
  X a{42};
  return a.v;
}

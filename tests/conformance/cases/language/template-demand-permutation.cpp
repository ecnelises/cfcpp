/* cf-test
purpose = "Simultaneously rename template parameters when identifiers trade positions."
clauses = ["temp.inst","temp.param"]
mode = "run"
result = 42
*/
template <class T, class U> struct A;
using B = A<int, bool>;
template <class U, class T> struct A {
  U first;
  T second;
};
int main() {
  B b{40, true};
  return b.first + int(b.second) + 1;
}

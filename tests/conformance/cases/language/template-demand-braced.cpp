/* cf-test
purpose = "An explicit braced temporary instantiates the class named by an alias."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
};
using X = A<int>;
int main() {
  auto v = X{42};
  return v.n;
}

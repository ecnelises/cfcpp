/* cf-test
purpose = "An unsatisfied alias constraint in a guide's return type removes the guide."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Box {
  T value;
  Box(T t) : value(t) {}
};
template <class T>
  requires(sizeof(T) > 8)
using Big = T;
template <class U> Box(U) -> Box<Big<U>>;
int main() {
  Box x(42);
  return x.value;
}

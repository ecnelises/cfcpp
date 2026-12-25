/* cf-test
purpose = "Rebind the parameters of a partial specialization after matching its class pattern."
clauses = ["temp.local", "temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
struct Pair { int a, b; };
template<class T> struct Cell;
template<class T> struct Cell<T *> { int get(); };
template<class V> int Cell<V *>::get() {
  V value{40, 2};
  return value.a + value.b;
}
int main() { Cell<Pair *> cell; return cell.get(); }

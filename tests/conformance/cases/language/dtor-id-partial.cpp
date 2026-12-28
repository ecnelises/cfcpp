/* cf-test
purpose = "Use the injected primary template through a partial specialization."
clauses = ["expr.prim.id.dtor", "temp.class", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Cell;
template<class T> struct Cell<T *> {};
template<class T> constexpr bool is_safe(Cell<T *> *p) {
  return noexcept(p->~Cell<T *>());
}
static_assert(is_safe<int>(nullptr));
int main() { return 42; }

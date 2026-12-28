/* cf-test
purpose = "Expand a type pack in a destructor call and destroy the active member once."
clauses = ["expr.prim.id.dtor", "temp.variadic", "class.union"]
mode = "run"
result = 42
*/
template<class...> struct Row {
  int *p;
  ~Row() { ++*p; }
};
template<class... T> void clear(Row<T...> *p) { p->~Row<T...>(); }
union Slot {
  Row<int, long> a;
  Slot(int *p) : a{p} {}
  ~Slot() {}
};
int main() {
  int n = 41;
  Slot s(&n);
  clear(&s.a);
  return n;
}

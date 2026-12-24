/* cf-test
purpose = "Select the base specialization of an explicitly destroyed object."
clauses = ["expr.ref", "basic.lookup.qual", "class.dtor", "temp.local"]
mode = "run"
result = 42
*/
int count;
template <class T> struct Part {
  ~Part() { count += 42; }
};
struct D : Part<int> {
  ~D() { count += 9; }
};
union Storage {
  D value;
  Storage() : value() {}
  ~Storage() {}
};
int main() {
  Storage s;
  s.value.Part<int>::~Part();
  return count;
}

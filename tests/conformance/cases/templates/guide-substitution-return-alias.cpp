/* cf-test
purpose = "Substitute a dependent member type in a selected guide's return type."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Record {
  T data;
  template <class U> Record(U u) : data(u.n) {}
};
struct Tag {
  using value_type = int;
  int n;
};
template <class I> Record(I) -> Record<typename I::value_type>;
int main() {
  Record r(Tag{42});
  return r.data;
}

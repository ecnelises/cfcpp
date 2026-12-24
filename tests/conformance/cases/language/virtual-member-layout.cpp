/* cf-test
purpose = "Read the completed class layout from a virtual member specialization"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Hook {
  virtual int size() const { return sizeof(T); }
};
struct A {
  Hook<A> hook;
  char buffer[19];
};
int main() {
  A a;
  return a.hook.size() == sizeof(A) ? 42 : 1;
}

/* cf-test
purpose = "Follow an earlier member typedef in an implicit guide"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <typename T> struct W {
  typedef T Value;
  typedef Value *Ptr;
  T value;
  W(Ptr p) : value(*p) {}
};
int main() {
  int n = 42;
  W w(&n);
  return w.value;
}

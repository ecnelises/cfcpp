/* cf-test
purpose = "A const qualifier on a pointer alias applies to the pointer as a whole"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct P {
  using Ptr = T *;
  T *value;
  P(const Ptr &p) : value(p) {}
};
int main() {
  int n = 41;
  const int *p = &n;
  P obj(p);
  P<const int> *verify = &obj;
  return *verify->value + 1;
}

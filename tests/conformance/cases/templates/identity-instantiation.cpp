/* cf-test
purpose = "The template specialization symbol ignores line numbers, parameter names and defaults"
clauses = ["temp.over.link", "temp.explicit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity.cc"]
*/
template<class T> int add(T value, int amount = 2);
extern template int add<int>(int, int);
template<class T> int stamp(T) { static int n = 0; return ++n; }
int peer();
int main() {
  if (peer() != 1 || stamp(0) != 2) return 0;
  return add(40);
}

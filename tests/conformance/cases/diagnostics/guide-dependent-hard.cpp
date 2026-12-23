/* cf-test
purpose = "Keep errors from class instantiation outside the immediate context."
clauses = ["over.match.class.deduct","temp.deduct"]
mode = "diagnose"
code = "E.lookup.type"
*/
template <class T> struct C {
  C(T) {}
  C(typename T::type, int) {} // cf-fail
};
int main() {
  C x(1);
  return 42;
}

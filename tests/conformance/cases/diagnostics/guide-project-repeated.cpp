/* cf-test
purpose = "Repeated alias arguments constrain multiple initializer elements."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T, class U> struct Pair {
  T a;
  U b;
};
template <class T> using Same = Pair<T, T>;
int main() {
  Same x{42, 2.0}; // cf-fail
}

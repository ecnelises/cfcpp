/* cf-test
purpose = "Check the alias constraint with deduced arguments."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct A {
  T n;
};
template <class T>
  requires(sizeof(T) == 1)
using Short = A<T>;
int main() {
  Short x{42}; // cf-fail
}

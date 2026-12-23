/* cf-test
purpose = "Substituting a template argument preserves the inactive member designated by a pointer"
clauses = ["temp.type","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
constexpr U u{.a = 42};
template <const int *p> int get() {
  return *p; // cf-fail
}
int main() { return get<&u.b>(); }

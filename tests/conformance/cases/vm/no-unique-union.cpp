/* cf-test
purpose = "Read through a potentially-overlapping member only while it belongs to the common sequence"
clauses = ["class.mem", "dcl.attr.nouniqueaddr", "class.union"]
mode = "vm-ub"
[cxx20]
mode = "run"
result = 42
[cxx23]
mode = "run"
result = 42
[cxx26]
code = "E.vm.ub.union"
*/
struct A { [[no_unique_address]] int n; };
struct B { [[no_unique_address]] int n; };
union U { A a; B b; };
int main() {
  U u{{42}};
  return u.b.n; // cf-fail
}

/* cf-test
purpose = "Round-trip nested records (including multi-level nesting) and nested scoped/unscoped enumerations with access specifiers through semantic module interfaces."
clauses = ["module.interface", "class.nest"]
mode = "run"
result = 42
units = ["units/semantic_nested_types.cppm"]
*/
import semantic_nested_types;

struct Derived : Outer {
  int read_prot() const {
    ProtInner p{7};
    return p.v;
  }
};

int main() {
  Outer::Inner in{10};
  Outer o{{in.get()}};
  if (o.run(Outer::Mode::Fast) != 20)
    return 1;
  Outer::Deep::Leaf leaf{3};
  Derived d{{10}};
  int total = o.run(Outer::Mode::Fast) + Outer::Base + Outer::Extra +
              leaf.z + d.read_prot();
  return total;
}

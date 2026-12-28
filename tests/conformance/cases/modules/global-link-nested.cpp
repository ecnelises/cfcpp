/* cf-test
purpose = "Resolve a nested parameter type through its globally attached enclosing class."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_nested.cppm"]
mode = "run"
result = 42
*/
namespace wire {
struct Outer {
  struct Pair {
    int x;
  };
};
int value(Outer::Pair);
} // namespace wire
int main() { return wire::value({42}); }

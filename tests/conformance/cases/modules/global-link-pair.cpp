/* cf-test
purpose = "Pass an aggregate with global attachment by value across a module boundary."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_pair.cppm"]
mode = "run"
result = 42
*/
namespace wire {
struct Pair {
  int a, b;
};
int sum(Pair);
} // namespace wire
int main() { return wire::sum({12, 30}); }

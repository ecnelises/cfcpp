/* cf-test
purpose = "Pass a scoped enumeration with global attachment across translation units."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_enum.cppm"]
mode = "run"
result = 42
*/
namespace wire {
enum class Flag { A = 42 };
int get(Flag);
} // namespace wire
int main() { return wire::get(wire::Flag::A); }

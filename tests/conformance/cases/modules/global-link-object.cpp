/* cf-test
purpose = "Read a namespace object attached to the global module from a non-module unit."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_object.cppm"]
mode = "run"
result = 42
*/
namespace wire {
extern int offset;
}
int main() { return wire::offset; }

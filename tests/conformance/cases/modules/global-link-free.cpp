/* cf-test
purpose = "Call a namespace function defined in a linkage specification without importing its module."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_free.cppm"]
mode = "run"
result = 42
*/
namespace wire {
int twice(int);
}
int main() { return wire::twice(21); }

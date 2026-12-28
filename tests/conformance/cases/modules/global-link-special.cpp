/* cf-test
purpose = "Bind an explicit instantiation supplied by a module to a call in a non-module unit."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_special.cppm"]
mode = "run"
result = 42
*/
namespace wire {
template<class T> int twice(T);
}
int main() { return wire::twice(21); }

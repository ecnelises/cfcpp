/* cf-test
purpose = "An aggregate element with a nested list is copy-list-initialized."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum class E : int {};
struct A {
  E e;
};
int main() {
  A a = {{42}}; // cf-fail
}

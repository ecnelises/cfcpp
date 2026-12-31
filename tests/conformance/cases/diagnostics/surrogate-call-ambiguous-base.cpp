/* cf-test
purpose = "An inherited conversion cannot use an ambiguous base subobject."
clauses = ["over.call.object", "class.mi"]
mode = "diagnose"
code = "E.class.conversion"
*/
using Fn = int (*)(int);
struct Base { operator Fn() const; };
struct Left : Base {};
struct Right : Base {};
struct Task : Left, Right {};
int main() {
  return Task{}(40); // cf-fail
}

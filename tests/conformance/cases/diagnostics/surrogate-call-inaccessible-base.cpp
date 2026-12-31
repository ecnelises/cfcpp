/* cf-test
purpose = "An inherited conversion cannot cross an inaccessible base."
clauses = ["over.call.object", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
using Fn = int (*)(int);
struct Base { operator Fn() const; };
struct Task : private Base {};
int main() {
  return Task{}(40); // cf-fail
}

/* cf-test
purpose = "Value-initialize the empty sublists after obtaining the other element's type."
clauses = ["dcl.type.auto.deduct", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
int main() {
  auto values = {{}, 42, {}};
  return values.begin()[0] + values.begin()[1] + values.begin()[2];
}

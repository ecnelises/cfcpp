/* cf-test
purpose = "A deleted conversion beats an ellipsis before the call is diagnosed."
clauses = ["over.best.ics", "over.ics.rank", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Value {
  operator int() const = delete;
};
int pick(int);
int pick(...);
int main() {
  return pick(Value{}); // cf-fail
}

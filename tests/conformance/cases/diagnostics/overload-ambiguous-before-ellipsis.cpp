/* cf-test
purpose = "An ambiguous conversion sequence remains better than an ellipsis."
clauses = ["over.best.ics", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Value {
  operator short() const;
  operator unsigned short() const;
};
int pick(int);
int pick(...);
int main() {
  return pick(Value{}); // cf-fail
}

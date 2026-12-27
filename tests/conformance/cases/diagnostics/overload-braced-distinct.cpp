/* cf-test
purpose = "Different conversion functions in a single-element list do not order two scalar overloads."
clauses = ["over.ics.list", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Value {
  operator int() const;
  operator long() const;
};
int pick(int);
int pick(long);
int main() {
  return pick({Value{}}); // cf-fail
}

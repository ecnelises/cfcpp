/* cf-test
purpose = "Deduction guides stay unordered when their conversion functions differ."
clauses = ["over.match.class.deduct", "over.ics.rank"]
mode = "diagnose"
code = "E.template.deduction"
*/
struct X {
  operator int() const;
  operator long() const;
};
template <class T> struct Box { Box(X) {} };
Box(int) -> Box<int>;
Box(long) -> Box<long>;
Box box{X{}}; // cf-fail

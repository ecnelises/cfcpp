/* cf-test
purpose = "Access checking resumes inside the body of a nested member class template specialization."
clauses = ["temp.spec", "temp.expl.spec", "class.access"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
class Secret {
  using Word = int;
};
template <class T> struct Outer {
  template <class U> struct Inner {};
};
template <> template <> struct Outer<int>::Inner<long> {
  Secret::Word value; // cf-fail
};

/* cf-test
purpose = "Matching a member template cannot interchange the inner and outer parameter positions."
clauses = ["temp.mem", "temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct Box {
  template<class U> T get(U);
};
template<class R> template<class V> V Box<R>::get(R v) { return v; } // cf-fail
Box<int> b;

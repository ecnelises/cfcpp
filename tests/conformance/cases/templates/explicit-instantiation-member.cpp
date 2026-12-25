/* cf-test
purpose = "An explicit definition forces a defined ordinary member body"
clauses = ["temp.explicit", "temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Record {
  int get() {
    static_assert(sizeof(T) == 0); // cf-fail
    return 0;
  }
};
template struct Record<long>;

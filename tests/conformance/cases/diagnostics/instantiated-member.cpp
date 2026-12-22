/* cf-test
purpose = "Selecting a member of a class specialization instantiates its dependent static assertion."
clauses = ["temp.inst","dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Guard {
    void check() {
        static_assert(sizeof(T) == 1); // cf-fail
    }
};
void f() { Guard<int>{}.check(); }

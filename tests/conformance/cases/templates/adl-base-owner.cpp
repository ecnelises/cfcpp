/* cf-test
purpose = "The enclosing class of a nested base does not contribute its own hidden friends."
clauses = ["basic.lookup.argdep", "temp.inst"]
mode = "run"
result = 42
*/
struct Owner { struct B{}; template<class T> friend int pick(T){return 1;} };
struct D: Owner::B {};
int pick(...){return 42;}
int main(){D d;return pick(d);}

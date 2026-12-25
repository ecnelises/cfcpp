/* cf-test
purpose = "A declaration alone does not require a non-inline function definition"
clauses = ["temp.explicit", "temp.inst"]
mode = "accept"
*/
template<class T> int pick(T x) { return x.no_member; }
extern template int pick(int);
int use() { return pick(20); }

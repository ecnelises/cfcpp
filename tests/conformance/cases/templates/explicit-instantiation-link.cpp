/* cf-test
purpose = "Explicit definitions in a separate translation unit supply both a free template and a class member"
clauses = ["temp.explicit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/explicit.cc"]
*/
template<class T> int scale(T);
extern template int scale<int>(int);
template<class T> struct Box { int get(T n) { return 2 + n; } };
extern template struct Box<int>;
int main() {return scale(19) + Box<int>{}.get(2);}

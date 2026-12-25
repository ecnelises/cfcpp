/* cf-test
purpose = "Variable templates and concepts may consume identical defaults after a previous explicit application."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-value-same.cc"]
*/
template<class T = int> concept Good = true;
template<class T = int> inline constexpr int number = 21;
inline int check() {
    static_assert(Good<int> && Good<>);
    return number<int> == 21 ? number<> : 0;
}
int peer();
int main() { return check() + peer(); }
